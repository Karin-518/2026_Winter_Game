#include <DxLib.h>
#include "../Application.h"
#include "ShaderUtility.h"

namespace
{
	// 読み込み失敗を画面にも表示
	void ShowLoadError(const std::string& fileName)
	{
		ShaderUtility::Warning("シェーダーの読み込みに失敗しました：" + fileName);

#ifdef _DEBUG
		printfDx("シェーダーの読み込みに失敗：%s\n", fileName.c_str());
#endif //_DEBUG
	}
}

int ShaderUtility::LoadVertex(const std::string& fileName)
{
	int handle = LoadVertexShader((Application::PATH_SHADER + fileName).c_str());
	if (handle == -1)
	{
		ShowLoadError(fileName);
	}
	return handle;
}

int ShaderUtility::LoadPixel(const std::string& fileName)
{
	int handle = LoadPixelShader((Application::PATH_SHADER + fileName).c_str());
	if (handle == -1)
	{
		ShowLoadError(fileName);
	}
	return handle;
}

void ShaderUtility::Warning(const std::string& message)
{
#ifdef _DEBUG
	std::string line = "[Shader] " + message + "\n";
	OutputDebugStringA(line.c_str());
#endif //_DEBUG
}