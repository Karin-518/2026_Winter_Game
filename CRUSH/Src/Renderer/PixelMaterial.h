#pragma once
#include <string>
#include <vector>
#include <DxLib.h>
#include "RendererTypes.h"
#include "ShaderConstantBuffer.h"

class PixelMaterial
{
public:

	// 設定できる最大のテクスチャの数
	static constexpr int MAX_TEXTURES = 4;

	// shaderFileName    ：シェーダーファイル名(Data/Shader/ から下)
	// constBufFloat4Size：定数バッファの確保サイズ(FLOAT4をいくつ作るか)
	PixelMaterial(const std::string& shaderFileName, int constBufFloat4Size);

	// デストラクタ
	~PixelMaterial(void);

	// ハンドルを持っているのでコピー禁止
	PixelMaterial(const PixelMaterial&) = delete;
	PixelMaterial& operator=(const PixelMaterial&) = delete;

	// 定数バッファを追加
	void AddConstBuf(const FLOAT4& constBuf);

	// 定数バッファを更新
	void SetConstBuf(int idx, const FLOAT4& constBuf);

	// テクスチャを追加
	void AddTextureBuf(int texture);

	// テクスチャを更新
	void SetTextureBuf(int idx, int texture);

	// シェーダー
	int GetShader(void) const {	return shader_; }

	// 定数バッファ
	const ShaderConstantBuffer& GetConstantBuffer(void) const { return constBuf_; }

	// テクスチャ
	const std::vector<int>& GetTextures(void) const { return textures_; }

	// テクスチャアドレス
	TEXADDRESS GetTextureAddress(void) const { return texAddress_; }
	void SetTextureAddress(TEXADDRESS texAddress) { texAddress_ = texAddress; }

private:

	// シェーダーファイル名
	std::string shaderFileName_;

	// シェーダー
	int shader_;

	// 定数バッファ
	ShaderConstantBuffer constBuf_;

	// テクスチャアドレス
	TEXADDRESS texAddress_;

	// テクスチャ
	std::vector<int> textures_;
};