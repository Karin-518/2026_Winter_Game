#pragma once
#include <DxLib.h>
#include "RendererBase.h"
#include "ModelMaterial.h"

// ModelMaterialを使って、3Dモデルを描画する
class ModelRenderer : public RendererBase
{
public:

	// modelId：描画するモデルのハンドル(持ち主のメンバ変数を参照する)
	ModelRenderer(int& modelId, ModelMaterial& modelMaterial);

	~ModelRenderer(void) override;

protected:

	void SetUpShader(void) override;

	void DrawMain(void) override;

	void CleanUpShader(void) override;

	TEXADDRESS GetTextureAddress(void) const override;

private:

	// モデルのハンドル
	int& modelId_;

	// モデルマテリアル
	ModelMaterial& modelMaterial_;

	// テクスチャをセット / 解除
	void BindTextures(void);

	void UnbindTextures(void);
};