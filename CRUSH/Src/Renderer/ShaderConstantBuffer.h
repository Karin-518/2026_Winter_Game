#pragma once
#include <string>
#include <vector>
#include <DxLib.h>
#include "RendererTypes.h"

// 自作の定数バッファ1つ分
// ・CPU側の値(FLOAT4の配列)を持つ
// ・Apply()でGPUに書き込んでスロットにセットする
class ShaderConstantBuffer
{
public:

	// float4Size：FLOAT4をいくつ使うか
	// ownerName ：警告に出す名前(シェーダーのファイル名など)
	ShaderConstantBuffer(int float4Size, const std::string& ownerName);

	~ShaderConstantBuffer(void);

	// ハンドルを持っているのでコピー禁止
	ShaderConstantBuffer(const ShaderConstantBuffer&) = delete;
	ShaderConstantBuffer& operator=(const ShaderConstantBuffer&) = delete;

	// 値を末尾に追加する
	void Add(const FLOAT4& value);

	// 追加済みの値を書き換える
	void Set(int index, const FLOAT4& value);

	// 値をGPUに書き込んで、指定のスロットにセットする
	void Apply(int shaderType, CONST_BUF_SLOT slot) const;

	// CPU側の値
	const std::vector<FLOAT4>& GetValues(void) const { return values_; }

private:

	// 定数バッファのハンドル
	int handle_;

	// 確保したFLOAT4の数
	int float4Size_;

	// 警告に出す名前
	std::string ownerName_;

	// CPU側の値
	std::vector<FLOAT4> values_;
};