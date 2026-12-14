#pragma once
#include <string>
#include <map>
#include <DxLib.h>
#include "RendererTypes.h"
#include "ShaderConstantBuffer.h"

class ModelMaterial
{
public:

	// 設定できる最大のテクスチャの数
	static constexpr int MAX_TEXTURES = 4;

	// shaderFileNameVS / PS      ：シェーダーファイル名(Data/Shader/ から下)
	// constBufFloat4SizeVS / PS  ：定数バッファの確保サイズ(FLOAT4をいくつ作るか)
	ModelMaterial(
		const std::string& shaderFileNameVS, int constBufFloat4SizeVS,
		const std::string& shaderFileNamePS, int constBufFloat4SizePS);

	~ModelMaterial(void);

	// ハンドルを持っているのでコピー禁止
	ModelMaterial(const ModelMaterial&) = delete;
	ModelMaterial& operator=(const ModelMaterial&) = delete;

	// 定数バッファを追加
	void AddConstBufVS(const FLOAT4& constBuf);
	void AddConstBufPS(const FLOAT4& constBuf);

	// 定数バッファを更新
	void SetConstBufVS(int idx, const FLOAT4& constBuf);
	void SetConstBufPS(int idx, const FLOAT4& constBuf);

	// テクスチャを設定(slot：HLSLの register(t〇) の番号)
	void SetTextureBuf(int slot, int texture);

	// シェーダー
	int GetShaderVS(void) const { return shaderVS_; }
	int GetShaderPS(void) const { return shaderPS_; }

	// 定数バッファ
	const ShaderConstantBuffer& GetConstantBufferVS(void) const { return constBufVS_; }
	const ShaderConstantBuffer& GetConstantBufferPS(void) const { return constBufPS_; }

	// テクスチャ(キー：スロット番号、値：画像ハンドル)
	const std::map<int, int>& GetTextures(void) const { return textures_; }

	// テクスチャアドレス
	TEXADDRESS GetTextureAddress(void) const { return texAddress_; }
	void SetTextureAddress(TEXADDRESS texAddress) { texAddress_ = texAddress; }

	// 型ごとの頂点シェーダーを追加
	void AddShaderVS(int vertexType, const std::string& shaderFileName);

	// 頂点の型に合った頂点シェーダー
	int GetShaderVS(int vertexType) const;

private:

	// ピクセルシェーダーのファイル名(警告用)
	std::string shaderFileNamePS_;

	// 頂点シェーダー
	int shaderVS_;

	// ピクセルシェーダー
	int shaderPS_;

	// 頂点シェーダー用の定数バッファ
	ShaderConstantBuffer constBufVS_;

	// ピクセルシェーダー用の定数バッファ
	ShaderConstantBuffer constBufPS_;

	// テクスチャアドレス
	TEXADDRESS texAddress_;

	// テクスチャ
	std::map<int, int> textures_;

	// 型ごとの頂点シェーダー
	std::map<int, int> shaderVSByType_;
};