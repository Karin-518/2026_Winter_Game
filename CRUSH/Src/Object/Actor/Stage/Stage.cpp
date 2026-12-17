#include <cmath>
#include <algorithm>
#include "../../../Resource/ResourceManager.h"
#include "../../../Renderer/ModelMaterial.h"
#include "../../../Renderer/ModelRenderer.h"
#include "../../Collider/Model/ColliderModel.h"

#include "Stage.h"

namespace
{
	// 移動範囲の半径
	constexpr float AREA_RADIUS = 2000.0f;

	// 範囲の端とみなす、これ以下の距離
	constexpr float AREA_EPSILON = 0.001f;

	// デバッグ表示で円を描く分割数
	constexpr int AREA_DEBUG_DIV_NUM = 64;

	// デバッグ表示の円の高さ
	constexpr float AREA_DEBUG_HEIGHT = 5.0f;

	// デバッグ表示の色
	constexpr unsigned int AREA_DEBUG_COLOR = 0x00ffff;

	// 頂点シェーダー
	const std::string STATIC_MESH_VS = "StaticMeshVS.vso";

	// ピクセルシェーダー
	const std::string STATIC_MESH_PS = "ModelPS.pso";
	const std::string FOREST_PS = "ForestPS.pso";

	// 定数バッファを使わない
	constexpr int NO_CONST_BUF = 0;
}

Stage::Stage(void)
	:
	modelId_(-1),
	decorationModelId_(-1),
	pos_({}),
	collider_(nullptr),
	areaCenter_({}),
	areaRadius_(0.0f),
	decoration_()
{
}

Stage::~Stage(void)
{
}

void Stage::Init(void)
{
	// モデルの位置
	pos_ = { 0.0f, 0.0f, 0.0f };

	// モデルの位置を設定
	MV1SetPosition(modelId_, pos_);
	MV1SetPosition(decorationModelId_, pos_);

	// 衝突判定情報の構築
	MV1SetupCollInfo(modelId_, -1);

	// 当たり判定の生成
	if (collider_ == nullptr)
	{
		collider_ = new ColliderModel(ColliderBase::TAG::STAGE, modelId_);
	}

	// 移動範囲の設定
	InitArea();

	// シェーダーの初期化
	InitShader();
}

void Stage::InitArea(void)
{
	// 位置を反映したワールド座標でポリゴン情報を作る
	MV1SetupReferenceMesh(modelId_, -1, TRUE);
	MV1_REF_POLYGONLIST ref = MV1GetReferenceMesh(modelId_, -1, TRUE);

	// 地面の箱の真ん中を中心にする
	areaCenter_ = VScale(VAdd(ref.MinPosition, ref.MaxPosition), 0.5f);
	areaCenter_.y = 0.0f;

	// 半径は定数で決める
	areaRadius_ = AREA_RADIUS;

	// 半径を決める目安に、地面の半分の大きさをログに残す
	float halfX = (ref.MaxPosition.x - ref.MinPosition.x) * 0.5f;
	float halfZ = (ref.MaxPosition.z - ref.MinPosition.z) * 0.5f;
	ErrorLogFmtAdd("Stage area center(%.1f, %.1f) radius %.1f / ground half size(%.1f, %.1f)",
		areaCenter_.x, areaCenter_.z, areaRadius_, halfX, halfZ);

	MV1TerminateReferenceMesh(modelId_, -1, TRUE);
}

float Stage::CalcInnerRadius(float bodyRadius) const
{
	return (std::max)(areaRadius_ - bodyRadius, 0.0f);
}

void Stage::InitShader(void)
{
	// もう準備してあれば作り直さない
	if (modelRenderer_ != nullptr)
	{
		return;
	}

	// 床用のシェーダーを準備
	modelMaterial_ = std::make_unique<ModelMaterial>(
		STATIC_MESH_VS, NO_CONST_BUF,
		STATIC_MESH_PS, NO_CONST_BUF);

	modelRenderer_ = std::make_unique<ModelRenderer>(*modelMaterial_);

	// 森用のシェーダーを準備
	forestMaterial_ = std::make_unique<ModelMaterial>(
		STATIC_MESH_VS, NO_CONST_BUF,
		FOREST_PS, NO_CONST_BUF);

	forestRenderer_ = std::make_unique<ModelRenderer>(*forestMaterial_);
}

VECTOR Stage::ClampToArea(const VECTOR& pos, float bodyRadius) const
{
	float radius = CalcInnerRadius(bodyRadius);

	// 中心からの横のずれ
	float dx = pos.x - areaCenter_.x;
	float dz = pos.z - areaCenter_.z;
	float dist = sqrtf(dx * dx + dz * dz);

	// 範囲の中なら、そのまま
	if (dist <= radius) return pos;

	// 中心に重なっているときは向きが決まらないので、中心に置く
	if (dist < AREA_EPSILON) return { areaCenter_.x, pos.y, areaCenter_.z };

	// 円の縁まで引き戻す
	float scale = radius / dist;
	return { areaCenter_.x + dx * scale, pos.y, areaCenter_.z + dz * scale };
}

float Stage::CalcMovableDistance(const VECTOR& pos, const VECTOR& dir, float bodyRadius) const
{
	float radius = CalcInnerRadius(bodyRadius);

	// 横の向きだけ使う
	float dirX = dir.x;
	float dirZ = dir.z;
	float dirLen = sqrtf(dirX * dirX + dirZ * dirZ);

	// 向きがないなら進めない
	if (dirLen < AREA_EPSILON) return 0.0f;
	dirX /= dirLen;
	dirZ /= dirLen;

	// 中心から見た位置
	float ox = pos.x - areaCenter_.x;
	float oz = pos.z - areaCenter_.z;

	// 半直線と円の交点: t^2 + 2bt + c = 0
	float b = ox * dirX + oz * dirZ;
	float c = ox * ox + oz * oz - radius * radius;

	// 円と交わらない向きなら進めない
	float disc = b * b - c;
	if (disc < 0.0f) return 0.0f;

	// 前方の交点までの距離
	float t = -b + sqrtf(disc);
	return (std::max)(t, 0.0f);
}

void Stage::Load(void)
{
	// ステージモデルの読み込み
	modelId_ = ResourceManager::GetInstance()->Load(ResourceManager::SRC::STAGE_GROUND).GetHandleId();
	decorationModelId_ = MV1LoadModel("Data/Model/Stage/Forest.mv1");

	// ステージの装飾を読み込み
	//decoration_.Load("Data/Json/StagePlacement.json");
}

void Stage::LoadEnd(void)
{
	Init();
}

void Stage::Update(void)
{
}

void Stage::Draw(void)
{

	// ステージモデル描画
	modelRenderer_->Draw(modelId_);
	forestRenderer_->Draw(decorationModelId_);

	// 装飾の描画
	//decoration_.Draw();

#ifdef _DEBUG
	// 移動範囲のデバッグ表示
	const float step = DX_PI_F * 2.0f / AREA_DEBUG_DIV_NUM;
	for (int i = 0; i < AREA_DEBUG_DIV_NUM; i++)
	{
		float a0 = step * i;
		float a1 = step * (i + 1);
		VECTOR p0 = { areaCenter_.x + sinf(a0) * areaRadius_, pos_.y + AREA_DEBUG_HEIGHT, areaCenter_.z + cosf(a0) * areaRadius_ };
		VECTOR p1 = { areaCenter_.x + sinf(a1) * areaRadius_, pos_.y + AREA_DEBUG_HEIGHT, areaCenter_.z + cosf(a1) * areaRadius_ };
		DrawLine3D(p0, p1, AREA_DEBUG_COLOR);
	}
#endif //_DEBUG
}

void Stage::Release(void)
{
	delete collider_;
	collider_ = nullptr;

	modelId_ = -1;

	MV1DeleteModel(decorationModelId_);
	decorationModelId_ = -1;

	//decoration_.Release();
}