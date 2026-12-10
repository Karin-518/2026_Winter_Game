#include "ShaderUtility.h"
#include "ShaderConstantBuffer.h"

ShaderConstantBuffer::ShaderConstantBuffer(int float4Size, const std::string& ownerName)
	:
	handle_(-1),
	float4Size_(float4Size),
	ownerName_(ownerName),
	values_()
{
	// 使わない(0個)ときは作らない
	if (float4Size_ <= 0)
	{
		return;
	}

	handle_ = CreateShaderConstantBuffer(sizeof(FLOAT4) * float4Size_);
	values_.reserve(float4Size_);
}

ShaderConstantBuffer::~ShaderConstantBuffer(void)
{
	if (handle_ != -1)
	{
		DeleteShaderConstantBuffer(handle_);
	}
}

void ShaderConstantBuffer::Add(const FLOAT4& value)
{
	// 確保した数を超えて追加しようとした
	if (static_cast<int>(values_.size()) >= float4Size_)
	{
		ShaderUtility::Warning("定数バッファがいっぱいで追加できません：" + ownerName_);
		return;
	}

	values_.emplace_back(value);
}

void ShaderConstantBuffer::Set(int index, const FLOAT4& value)
{
	// まだ追加していない番号を書き換えようとした
	if (index < 0 || index >= static_cast<int>(values_.size()))
	{
		ShaderUtility::Warning(
			"定数バッファの範囲外にSetしました：" + ownerName_ +
			" 番号=" + std::to_string(index));
		return;
	}

	values_[index] = value;
}

void ShaderConstantBuffer::Apply(int shaderType, CONST_BUF_SLOT slot) const
{
	if (handle_ == -1)
	{
		return;
	}

	// GPUに渡すメモリの先頭
	FLOAT4* gpuValues = static_cast<FLOAT4*>(GetBufferShaderConstantBuffer(handle_));

	// CPU側の値を順番にコピー
	int valueCount = static_cast<int>(values_.size());
	for (int i = 0; i < valueCount; i++)
	{
		gpuValues[i] = values_[i];
	}

	// 書き込んだ内容を反映して、スロットにセット
	UpdateShaderConstantBuffer(handle_);
	SetShaderConstantBuffer(handle_, shaderType, static_cast<int>(slot));
}
