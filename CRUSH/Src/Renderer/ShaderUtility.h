#pragma once
#include <string>

namespace ShaderUtility
{
	// 頂点シェーダーを読み込む
	int LoadVertex(const std::string& fileName);

	// ピクセルシェーダーを読み込む
	int LoadPixel(const std::string& fileName);

	// 出力ウィンドウに警告を出す
	void Warning(const std::string& message);
}