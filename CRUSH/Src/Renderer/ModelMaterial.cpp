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
	textures_(),
	shaderVSByType_()
{
}

ModelMaterial::~ModelMaterial(void)
{
	// 型ごとの頂点シェーダーを解放
	for (const auto& pair : shaderVSByType_)
	{
		// pair.first：頂点の型、pair.second：頂点シェーダーのハンドル
		if (pair.second != -1)
		{
			DeleteShader(pair.second);
		}
	}
	shaderVSByType_.clear();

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

void ModelMaterial::AddShaderVS(int vertexType, const std::string& shaderFileName)
{
	// 読み込み
	int shaderHandle = ShaderUtility::LoadVertex(shaderFileName);
	if (shaderHandle == -1)
	{
		return;
	}

	// 同じ型がもう登録されていたら、古い方を解放してから上書きする
	auto registered = shaderVSByType_.find(vertexType);
	if (registered != shaderVSByType_.end())
	{
		DeleteShader(registered->second);
	}

	shaderVSByType_[vertexType] = shaderHandle;
}

int ModelMaterial::GetShaderVS(int vertexType) const
{
	auto registered = shaderVSByType_.find(vertexType);

	// 登録されていない型なら、型の指定なしの頂点シェーダーを使う
	if (registered == shaderVSByType_.end())
	{
		return shaderVS_;
	}

	return registered->second;
}