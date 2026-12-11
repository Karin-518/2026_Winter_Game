#include "ModelRenderer.h"

ModelRenderer::ModelRenderer(ModelMaterial& modelMaterial)
	:
	drawModelId_(-1),
	modelMaterial_(modelMaterial)
{
}

ModelRenderer::~ModelRenderer(void)
{
}

void ModelRenderer::Draw(int modelId)
{
	drawModelId_ = modelId;

	RendererBase::Draw();
}

void ModelRenderer::SetUpShader(void)
{
	// オリジナルシェーダー設定(ON)
	MV1SetUseOrigShader(true);

	// 頂点シェーダー
	modelMaterial_.GetConstantBufferVS().Apply(DX_SHADERTYPE_VERTEX, CONST_BUF_SLOT::VS_USER);
	SetUseVertexShader(modelMaterial_.GetShaderVS());

	// ピクセルシェーダー
	BindTextures();
	modelMaterial_.GetConstantBufferPS().Apply(DX_SHADERTYPE_PIXEL, CONST_BUF_SLOT::PS_USER);
	SetUsePixelShader(modelMaterial_.GetShaderPS());
}

void ModelRenderer::DrawMain(void)
{
	MV1DrawModel(drawModelId_);
}

void ModelRenderer::CleanUpShader(void)
{
	UnbindTextures();

	// シェーダー解除
	SetUseVertexShader(-1);
	SetUsePixelShader(-1);

	// オリジナルシェーダー設定(OFF)
	MV1SetUseOrigShader(false);
}

TEXADDRESS ModelRenderer::GetTextureAddress(void) const
{
	return modelMaterial_.GetTextureAddress();
}

void ModelRenderer::BindTextures(void)
{
	const auto& textures = modelMaterial_.GetTextures();

	// テクスチャを使わないときは、前に使ったテクスチャを引き継がないように外す
	if (textures.empty())
	{
		SetUseTextureToShader(0, -1);
		return;
	}

	// pair.first：スロット番号、pair.second：画像ハンドル
	for (const auto& pair : textures)
	{
		SetUseTextureToShader(pair.first, pair.second);
	}
}

void ModelRenderer::UnbindTextures(void)
{
	const auto& textures = modelMaterial_.GetTextures();

	if (textures.empty())
	{
		SetUseTextureToShader(0, -1);
		return;
	}

	for (const auto& pair : textures)
	{
		SetUseTextureToShader(pair.first, -1);
	}
}
