#include <cmath>
#include <limits>
#include "../../Application.h"
#include "../../Common/Math/Math.h"
#include "../../Common/Math/MatrixUtility.h"
#include "../../Renderer/ModelMaterial.h"
#include "../../Renderer/ModelRenderer.h"
#include "../Common/AnimationController/AnimationController.h"
#include "../Collider/Line/ColliderLine.h"
#include "../Collider/Capsule/ColliderCapsule.h"
#include "../Collider/Model/ColliderModel.h"
#include "../Collider/Pushbox.h"
#include "Stage/Stage.h"

#include "ActorBase.h"

namespace
{
	// 重力
	constexpr float GRAVITY = 0.8f;

	// これより横のずれが小さいときは、押し出す向きが決められないとみなす
	constexpr float PUSH_DIR_MIN_DIST = 0.001f;

	// スキンメッシュ用のシェーダーファイル名(頂点の型ごと)
	const std::string SKIN_MESH_VS_4FRAME = "SkinMesh4FrameVS.vso";
	const std::string SKIN_MESH_VS_8FRAME = "SkinMesh8FrameVS.vso";
	const std::string SKIN_MESH_VS_NMAP_4FRAME = "SkinMeshNmap4FrameVS.vso";
	const std::string SKIN_MESH_VS_NMAP_8FRAME = "SkinMeshNmap8FrameVS.vso";

	// スキンメッシュ用のピクセルシェーダー
	const std::string SKIN_MESH_PS = "ModelPS.pso";

	// 定数バッファを使わない
	constexpr int NO_CONST_BUF = 0;
}

ActorBase::ActorBase(void)
	:
	animationController_(nullptr),
	animType_(0),
	modelId_(-1),
	pos_({}),
	angle_({}),
	localAngle_({}),
	scale_({}),
	groundLine_(nullptr),
	bodyCapsule_(nullptr),
	stageArea_(nullptr),
	preInputDir_({}),
	moveDir_({}),
	jumpPow_(0.0f),
	modelMaterial_(nullptr),
	modelRenderer_(nullptr)
{ 
}

ActorBase::~ActorBase(void)
{
}

void ActorBase::Init(void)
{
	// Transform初期化
	InitTransform();

	// 当たり判定の作成
	if (groundLine_ == nullptr &&
		bodyCapsule_ == nullptr)
	{
		InitCollider();
	}

	// アニメーションの初期化
	InitAnimation();

	// 初期化後の個別処理
	InitPost();
}

void ActorBase::Load(void)
{
	// リソースロード
	InitLoad();
}

void ActorBase::LoadEnd(void)
{
	// 初期化
	Init();
}

void ActorBase::Update(void)
{
	// プレイヤーの遅延回転処理
	DelayRotate();

	// 重力(加速度を速度に加算していく)
	jumpPow_ -= GRAVITY;

	// プレイヤーの座標に移動量(速度、ジャンプ力)を加算する
	pos_.y += jumpPow_;

	// 相手の体から押し出す
	// 壁判定より先に行うので、押し出された先が壁の中でも壁判定で戻される
	CollisionPush();

	// ステージとの当たり判定(壁 → 地面の順)
	// モデルに座標を渡す前に行うので、押し戻した位置がそのフレームで反映される
	CollisionWall();

	// 壁をすり抜けても、移動範囲の外には出さない
	ClampToStageArea();

	CollisionGround();

	// アニメーションの更新
	animationController_->Update();

	// モデルに回転を設定
	ApplyModelRot();

	// モデルに座標を設定
	ApplyModelPos();
}

void ActorBase::Draw(void)
{
	// シェーダーが準備されていればシェーダー付きで
	// なければDxLib標準で描画
	if (modelRenderer_ != nullptr)
	{
		modelRenderer_->Draw(modelId_);
	}
	else
	{
		MV1DrawModel(modelId_);
	}

#ifdef _DEBUG

	// 当たり判定のデバッグ表示
	if (bodyCapsule_ != nullptr)
	{
		bodyCapsule_->Draw();
	}

	if (groundLine_ != nullptr)
	{
		groundLine_->Draw();
	}

#endif // _DEBUG
}

void ActorBase::Release(void)
{
	modelId_ = -1;

	animationController_->Release();
	delete animationController_;
	animationController_ = nullptr;

	ReleaseCollider();
}

void ActorBase::AddGroundModel(const ColliderModel* model)
{
	// nullptr は登録しない
	if (model == nullptr) return;

	groundModels_.push_back(model);
}

void ActorBase::AddWallModel(const ColliderModel* model)
{
	// nullptr は登録しない
	if (model == nullptr) return;

	wallModels_.push_back(model);
}

void ActorBase::AddPushTarget(const Pushbox* pushbox)
{
	// nullptr は登録しない
	if (pushbox == nullptr) return;

	pushTargets_.push_back(pushbox);
}

float ActorBase::CalcMovableDistance(const VECTOR& dir) const
{
	// 移動範囲がなければ、どこまでも進める
	if (stageArea_ == nullptr) return (std::numeric_limits<float>::max)();

	return stageArea_->CalcMovableDistance(pos_, dir, GetBodyRadius());
}

float ActorBase::GetBodyRadius(void) const
{
	// カプセルがなければ0
	if (bodyCapsule_ == nullptr) return 0.0f;

	return bodyCapsule_->GetRadius();
}

void ActorBase::MoveByDir(float speed)
{
	// 方向×スピードで移動量を作って、座標に足して移動
	pos_ = VAdd(pos_, VScale(moveDir_, speed));
}

void ActorBase::DelayRotate(void)
{
	// 移動方向から角度に変換する
	float goal = atan2f(moveDir_.x, moveDir_.z);

	// 常に最短経路で補間
	angle_.y = Math::LerpAngle(angle_.y, goal, 0.2f);
}

void ActorBase::AddAnimation(int type, ResourceManager::SRC src, float speed)
{
	int handle = ResourceManager::GetInstance()->Load(src).GetHandleId();
	animationController_->Add(type, speed, handle);
}

void ActorBase::CollisionPush(void)
{
	if (bodyCapsule_ == nullptr) return;

	for (const Pushbox* pushbox : pushTargets_)
	{
		PushOutFrom(*pushbox);
	}
}

void ActorBase::PushOutFrom(const Pushbox& pushbox)
{
	// 相手のボーンの位置がまだ取れていない
	if (!pushbox.IsReady()) return;

	// 自分の体の線分の両端（pos_ に追従するので、押し出した後の位置で計算される）
	VECTOR bodyDownPos = bodyCapsule_->GetPosDown();
	VECTOR bodyTopPos = bodyCapsule_->GetPosTop();

	// 相手の線分の両端
	VECTOR targetStartPos = pushbox.GetStartPos();
	VECTOR targetEndPos = pushbox.GetEndPos();

	// 2本の線分が一番近づく点と、その距離の2乗を調べる
	SEGMENT_SEGMENT_RESULT segmentResult;
	Segment_Segment_Analyse(&bodyDownPos, &bodyTopPos, &targetStartPos, &targetEndPos, &segmentResult);

	// 離れていないといけない距離（半径の合計）
	float needDist = bodyCapsule_->GetRadius() + pushbox.GetRadius();

	// 重なっていなければ押し出さない
	if (segmentResult.SegA_SegB_MinDist_Square >= needDist * needDist) return;

	// 相手の一番近い点から、自分の一番近い点へのベクトル
	VECTOR diff = VSub(segmentResult.SegA_MinDist_Pos, segmentResult.SegB_MinDist_Pos);

	// 上下の差は押し出しでは動かさない（浮いたり沈んだりしないように）
	float diffY = diff.y;
	diff.y = 0.0f;

	// 今の横のずれ
	float distXZ = VSize(diff);

	// 上下の差を含めて needDist 離れるために必要な、横のずれ
	float needDistXZ = sqrtf(needDist * needDist - diffY * diffY);

	// 足りない分だけ横へ押し出す
	VECTOR pushDir = CalcPushDir(diff, distXZ);
	pos_ = VAdd(pos_, VScale(pushDir, needDistXZ - distXZ));
}

VECTOR ActorBase::CalcPushDir(const VECTOR& diffXZ, float distXZ) const
{
	// 横にずれていれば、相手から離れる向きへ押し出す
	if (distXZ > PUSH_DIR_MIN_DIST) return VScale(diffXZ, 1.0f / distXZ);

	// 真上・真下に重なって向きが決まらないときは、自分の後ろへ押し出す
	return VScale(GetForward(), -1.0f);
}

void ActorBase::CollisionWall(void)
{
	if (bodyCapsule_ == nullptr) return;

	for (const ColliderModel* stage : wallModels_)
	{
		bodyCapsule_->PushBackFromModel(*stage, pos_);
	}
}

void ActorBase::ClampToStageArea(void)
{
	if (stageArea_ == nullptr) return;

	pos_ = stageArea_->ClampToArea(pos_, GetBodyRadius());
}

void ActorBase::CollisionGround(void)
{
	if (groundLine_ == nullptr) return;

	bool isGround = false;
	for (const ColliderModel* stage : groundModels_)
	{
		isGround = groundLine_->SnapToGround(*stage, pos_) || isGround;
	}

	// 地面に立っていれば落下を止める
	if (isGround) jumpPow_ = 0.0f;
}

void ActorBase::ReleaseCollider(void)
{
	delete groundLine_;
	groundLine_ = nullptr;

	delete bodyCapsule_;
	bodyCapsule_ = nullptr;

	groundModels_.clear();
	wallModels_.clear();
	pushTargets_.clear();
	stageArea_ = nullptr;
}

void ActorBase::ApplyModelRot(void)
{
	// 行列の合成(子, 親と指定すると親⇒子の順に適用される)
	MATRIX mat = Matrix::Multiplication(localAngle_, angle_);

	// アニメが腰を左右に回した角度
	float rootYaw = animationController_->GetRootYaw(CalcRootParentMatrix());

	// その角度だけ逆に回して、アニメの回転を打ち消す
	MATRIX cancelRotMat = MGetRotY(-rootYaw);
	mat = Matrix::Multiplication(mat, cancelRotMat);

	// 回転行列をモデルに反映
	MV1SetRotationMatrix(modelId_, mat);
}

void ActorBase::ApplyModelPos(void)
{
	VECTOR rootMoveLocal = animationController_->GetRootMove();

	// 腰の親フレームの向き・大きさで、ワールドでの移動量に直す
	VECTOR rootMoveWorld = VTransformSR(rootMoveLocal, CalcRootParentMatrix());

	// 上下の動きは見た目に残す
	rootMoveWorld.y = 0.0f;

	MV1SetPosition(modelId_, VSub(pos_, rootMoveWorld));
}

MATRIX ActorBase::CalcRootParentMatrix(void) const
{
	int rootFrameIndex = animationController_->GetRootFrame();

	// 腰が未設定なら、モデル全体の行列
	if (rootFrameIndex == -1) return MV1GetLocalWorldMatrix(modelId_);

	int parentFrameIndex = MV1GetFrameParent(modelId_, rootFrameIndex);

	// 腰に親がないなら、モデル全体の行列
	if (parentFrameIndex < 0) return MV1GetLocalWorldMatrix(modelId_);

	return MV1GetFrameLocalWorldMatrix(modelId_, parentFrameIndex);
}

void ActorBase::InitSkinMeshShader(void)
{
	// もう準備してあれば作り直さない
	if (modelRenderer_ != nullptr)
	{
		return;
	}

	// 型の指定がないときは4FRAME用を使う
	modelMaterial_ = std::make_unique<ModelMaterial>(
		SKIN_MESH_VS_4FRAME, NO_CONST_BUF,
		SKIN_MESH_PS, NO_CONST_BUF);

	// 頂点の型ごとの頂点シェーダーを登録
	modelMaterial_->AddShaderVS(DX_MV1_VERTEX_TYPE_4FRAME, SKIN_MESH_VS_4FRAME);
	modelMaterial_->AddShaderVS(DX_MV1_VERTEX_TYPE_8FRAME, SKIN_MESH_VS_8FRAME);
	modelMaterial_->AddShaderVS(DX_MV1_VERTEX_TYPE_NMAP_4FRAME, SKIN_MESH_VS_NMAP_4FRAME);
	modelMaterial_->AddShaderVS(DX_MV1_VERTEX_TYPE_NMAP_8FRAME, SKIN_MESH_VS_NMAP_8FRAME);

	modelRenderer_ = std::make_unique<ModelRenderer>(*modelMaterial_);
}