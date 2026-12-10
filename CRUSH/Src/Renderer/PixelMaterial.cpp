#include "ShaderUtility.h"
#include "PixelMaterial.h"

PixelMaterial::PixelMaterial(const std::string& shaderFileName, int constBufFloat4Size)
	:
	shaderFileName_(shaderFileName),
	shader_(ShaderUtility::LoadPixel(shaderFileName)),
	constBuf_(constBufFloat4Size, shaderFileName),
	texAddress_(TEXADDRESS::CLAMP),
	textures_()
{
}

PixelMaterial::~PixelMaterial(void)
{
	if (shader_ != -1)
	{
		DeleteShader(shader_);
	}
}

void PixelMaterial::AddConstBuf(const FLOAT4& constBuf)
{
	constBuf_.Add(constBuf);
}

void PixelMaterial::SetConstBuf(int idx, const FLOAT4& constBuf)
{
	constBuf_.Set(idx, constBuf);
}

void PixelMaterial::AddTextureBuf(int texture)
{
	if (static_cast<int>(textures_.size()) >= MAX_TEXTURES)
	{
		ShaderUtility::Warning("テクスチャがいっぱいで追加できません：" + shaderFileName_);
		return;
	}

	textures_.emplace_back(texture);
}

void PixelMaterial::SetTextureBuf(int idx, int texture)
{
	if (idx < 0 || idx >= static_cast<int>(textures_.size()))
	{
		ShaderUtility::Warning(
			"テクスチャの範囲外にSetしました：" + shaderFileName_ +
			" 番号=" + std::to_string(idx));
		return;
	}

	textures_[idx] = texture;
}