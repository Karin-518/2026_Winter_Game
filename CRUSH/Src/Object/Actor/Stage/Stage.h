#pragma once
#include <memory>
#include <DxLib.h>
#include "StageDecoration.h"

class ColliderModel;
class ModelMaterial;
class ModelRenderer;

class Stage
{
public:

	// コンストラクタ
	Stage(void);

	// デストラクタ
	~Stage(void);

	// 初期化
	void Init(void);

	// ロード
	void Load(void);

	// ロード後
	void LoadEnd(void);

	// 更新
	void Update(void);
	
	// 描画
	void Draw(void);
	
	// 解放
	void Release(void);

	// ステージの当たり判定
	const ColliderModel* GetCollider(void) const { return collider_; }

	// 移動範囲の中に収めた座標を返す(XZ平面の円、高さはそのまま)
	VECTOR ClampToArea(const VECTOR& pos, float bodyRadius) const;

	// posからdirの方向へ、移動範囲の端まで進める距離
	float CalcMovableDistance(const VECTOR& pos, const VECTOR& dir, float bodyRadius) const;

private:

	// 地面モデルの大きさから移動範囲を決める
	void InitArea(void);

	// 体の大きさを引いた、体の中心が動ける半径
	float CalcInnerRadius(float bodyRadius) const;

	// ステージモデルのハンドルID
	int modelId_;
	int decorationModelId_;

	// ステージモデルの位置
	VECTOR pos_;

	// ステージの当たり判定
	ColliderModel* collider_;

	// 移動範囲の中心(yは使わない)
	VECTOR areaCenter_;

	// 移動範囲の半径
	float areaRadius_;

	// ステージの装飾
	StageDecoration decoration_;

	// マテリアル
	std::unique_ptr<ModelMaterial> modelMaterial_;
	std::unique_ptr<ModelMaterial> forestMaterial_;

	// レンダラー
	std::unique_ptr<ModelRenderer> modelRenderer_;
	std::unique_ptr<ModelRenderer> forestRenderer_;

	// シェーダーの初期化
	void InitShader(void);
};