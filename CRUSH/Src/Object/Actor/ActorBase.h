#pragma once
#include <vector>
#include <memory>
#include <DxLib.h>
#include "../../Resource/ResourceManager.h"

class AnimationController;
class ColliderLine;
class ColliderCapsule;
class ColliderModel;
class Pushbox;
class Stage;
class ModelMaterial;
class ModelRenderer;
struct HitInfo;

class ActorBase
{
public:

	// コンストラクタ
	ActorBase(void);

	// デストラクタ
	virtual ~ActorBase(void);

	// 初期化
	void Init(void);

	// 読み込み
	void Load(void);

	// 読み込み後
	void LoadEnd(void);

	// 更新
	virtual void Update(void);

	// 描画
	virtual void Draw(void);

	// 解放
	virtual void Release(void);

	// 座標を取得
	const VECTOR& GetPos(void) const { return pos_; }

	// 地面判定の相手を登録
	void AddGroundModel(const ColliderModel* model);

	// 壁判定の相手を登録
	void AddWallModel(const ColliderModel* model);

	// 押し出し判定の相手を登録
	void AddPushTarget(const Pushbox* pushbox);

	// 移動範囲を持つステージを登録
	void SetStageArea(const Stage* stage) { stageArea_ = stage; }

	// 今の位置からdirの方向へ、移動範囲の端まで進める距離
	float CalcMovableDistance(const VECTOR& dir) const;

	// 攻撃が当たりそうなときに呼ばれる
	virtual bool OnHit(const HitInfo& hitInfo) { return false; }

	// 自分の攻撃が当たった時に呼ばれる
	virtual void OnAttackHit(void) {}

	// 体の半径
	float GetBodyRadius(void) const;

	// 向いている方向
	VECTOR GetForward(void) const { return { sinf(angle_.y), 0.0f, cosf(angle_.y) }; }

	// 移動方向へ進む
	void MoveByDir(float speed);

	// 移動方向
	const VECTOR& GetMoveDir(void) const { return moveDir_; }

protected:

	// アニメーション制御
	AnimationController* animationController_;

	// アニメーション種別
	int animType_;

	// モデル情報
	// モデルのハンドル
	int modelId_;

	// 座標
	VECTOR pos_;

	// 角度
	VECTOR angle_;

	// ローカル角度
	VECTOR localAngle_;
	
	// 大きさ
	VECTOR scale_;

	// 足元の線分(地面判定用)
	ColliderLine* groundLine_;

	// 体のカプセル(壁判定用)
	ColliderCapsule* bodyCapsule_;

	// 地面判定の相手
	std::vector<const ColliderModel*> groundModels_;

	// 壁判定の相手
	std::vector<const ColliderModel*> wallModels_;

	// 押し出し判定の相手
	std::vector<const Pushbox*> pushTargets_;

	// 移動範囲を持つステージ
	const Stage* stageArea_;

	// パッド入力値の補間
	VECTOR preInputDir_;

	// 移動方向
	VECTOR moveDir_;

	// ジャンプ力
	float jumpPow_;

	// モデル用のシェーダー
	std::unique_ptr<ModelMaterial> modelMaterial_;

	// シェーダー付きでモデルを描画する
	std::unique_ptr<ModelRenderer> modelRenderer_;

	// リソースロード
	virtual void InitLoad(void) = 0;

	// 大きさ、回転、座標の初期化
	virtual void InitTransform(void) = 0;

	// 当たり判定の作成(派生クラスで形と大きさを決める)
	virtual void InitCollider(void) = 0;

	// アニメーションの初期化
	virtual void InitAnimation(void) = 0;

	// 初期化後の個別処理
	virtual void InitPost(void) = 0;

	// 遅延回転処理
	void DelayRotate(void);

	// リソースからアニメーションを登録する
	void AddAnimation(int type, ResourceManager::SRC src, float speed);

	// アニメーション追加のテンプレート
	template <typename T>
	void AddAnimation(T type, ResourceManager::SRC src, float speed)
	{
		AddAnimation(static_cast<int>(type), src, speed);
	}

	// 腰の親フレームの行列
	MATRIX CalcRootParentMatrix(void) const;

	// スキンメッシュ
	void InitSkinMeshShader(void);

private:
	
	// 押し出し判定の相手から押し出される
	void CollisionPush(void);

	// 相手のカプセル1つから押し出される
	void PushOutFrom(const Pushbox& pushbox);

	// 押し出す向き（XZ平面）
	VECTOR CalcPushDir(const VECTOR& diffXZ, float distXZ) const;

	// 壁から押し出す
	void CollisionWall(void);

	// 移動範囲の中に収める
	void ClampToStageArea(void);

	// 地面に合わせる
	void CollisionGround(void);

	// 当たり判定の解放
	void ReleaseCollider(void);

	// モデルに回転を設定
	void ApplyModelRot(void);

	// モデルに座標を設定
	void ApplyModelPos(void);
};