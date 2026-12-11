#pragma once
#include <DxLib.h>
#include "RendererBase.h"
#include "ModelMaterial.h"

// ModelMaterialを使って、3Dモデルを描画する
class ModelRenderer : public RendererBase
{
public:

	// コンストラクタ
	ModelRenderer(ModelMaterial& modelMaterial);

	// デストラクタ
	~ModelRenderer(void) override;

	// 描画
	void Draw(int modelId);

protected:

	// シェーダー・定数バッファ・テクスチャを設定
	void SetUpShader(void) override;

	// モデルを描画
	void DrawMain(void) override;

	// シェーダー・テクスチャの設定を解除
	void CleanUpShader(void) override;

	// 使うテクスチャアドレスタイプ
	TEXADDRESS GetTextureAddress(void) const override;

private:

	// 今描くモデル
	int drawModelId_;

	// モデルマテリアル
	ModelMaterial& modelMaterial_;

	// テクスチャをセット
	void BindTextures(void);

	// テクスチャの解除
	void UnbindTextures(void);
};