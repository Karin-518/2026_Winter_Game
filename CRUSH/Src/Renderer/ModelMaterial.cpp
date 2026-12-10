#include "ShaderUtility.h"
#include "ModelMaterial.h"

ModelMaterial::ModelMaterial(
	const std::string& shaderFileNameVS, int constBufFloat4SizeVS,
	const std::string& shaderFileNamePS, int constBufFloat4SizePS)
	:
	shaderFileNamePS_(shaderFileNamePS),
	shaderVS_(ShaderUtility::LoadVertex(shaderFileNameVS)),
	shaderPS_(ShaderUtility::LoadPixel(shaderFileNamePS)),
	constBufVS_(constBufFloat4SizeVS, shaderFileNameVS),
	constBufPS_(constBufFloat4SizePS, shaderFileNamePS),
	texAddress_(TEXADDRESS::CLAMP),
	textures_()
{
}

ModelMaterial::~ModelMaterial(void)
{
	if (shaderVS_ != -1)
	{
		DeleteShader(shaderVS_);
	}

	if (shaderPS_ != -1)
	{
		DeleteShader(shaderPS_);
	}
}

void ModelMaterial::AddConstBufVS(const FLOAT4& constBuf)
{
	constBufVS_.Add(constBuf);
}

void ModelMaterial::AddConstBufPS(const FLOAT4& constBuf)
{
	constBufPS_.Add(constBuf);
}

void ModelMaterial::SetConstBufVS(int idx, const FLOAT4& constBuf)
{
	constBufVS_.Set(idx, constBuf);
}

void ModelMaterial::SetConstBufPS(int idx, const FLOAT4& constBuf)
{
	constBufPS_.Set(idx, constBuf);
}

void ModelMaterial::SetTextureBuf(int slot, int texture)
{
	// 新しいスロットで、もう上限まで使っている
	bool isNewSlot = (textures_.count(slot) == 0);
	if (isNewSlot && static_cast<int>(textures_.size()) >= MAX_TEXTURES)
	{
		ShaderUtility::Warning("テクスチャがいっぱいで追加できません：" + shaderFileNamePS_);
		return;
	}

	// 追加・上書きどちらもこれでOK
	textures_[slot] = texture;
}