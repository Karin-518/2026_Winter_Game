#include <cmath>
#include <DxLib.h>
#include "../Application.h"
#include "PostProcess.h"

namespace
{
	// シェーダーファイル名
	const std::string SHADER_FILE_NAME = "PostProcess.pso";

	// 定数バッファの初期値
	constexpr FLOAT4 ZERO_PARAM = { 0.0f, 0.0f, 0.0f, 0.0f };
}

PostProcess::PostProcess(void)
	:
	material_(SHADER_FILE_NAME, static_cast<int>(PARAM_INDEX::MAX)),
	renderer_(material_),
	targetVignettePower_(0.0f),
	currentVignettePower_(0.0f)
{
	// 定数バッファを必要な数だけ用意する
	for (int i = 0; i < static_cast<int>(PARAM_INDEX::MAX); i++)
	{
		material_.AddConstBuf(ZERO_PARAM);
	}

	// 元の画面を入れる場所を用意する
	material_.AddTextureBuf(-1);

	// 画面の外を参照したら黒にする
	material_.SetTextureAddress(TEXADDRESS::BORDER);

	// 画面全体の四角形を作る
	Vector2 screenPos = { 0.0f, 0.0f };
	Vector2 screenSize = {
		static_cast<float>(Application::SCREEN_SIZE_X),
		static_cast<float>(Application::SCREEN_SIZE_Y) };
	renderer_.MakeSquereVertex(screenPos, screenSize);
}

PostProcess::~PostProcess(void)
{
}

void PostProcess::Update(void)
{
	Approach(currentVignettePower_, targetVignettePower_);
}

void PostProcess::Draw(int srcScreen)
{
	// 元の画面とパラメータをセット
	material_.SetTextureBuf(SRC_TEXTURE_INDEX, srcScreen);
	ApplyParams();

	// そのまま上書きする(半透明にしない)
	SetDrawBlendMode(DX_BLENDMODE_NOBLEND, 255);

	renderer_.Draw();
}

void PostProcess::Approach(float& current, float target)
{
	// 目標値とほぼ同じなら、ぴったり合わせる
	if (std::fabs(target - current) < ARRIVE_DISTANCE)
	{
		current = target;
		return;
	}

	// 差の一部だけ近づける
	current += (target - current) * LERP_SPEED;
}

void PostProcess::ApplyParams(void)
{
	FLOAT4 vignetteParam = { currentVignettePower_, 0.0f, 0.0f, 0.0f };
	material_.SetConstBuf(static_cast<int>(PARAM_INDEX::VIGNETTE), vignetteParam);
}