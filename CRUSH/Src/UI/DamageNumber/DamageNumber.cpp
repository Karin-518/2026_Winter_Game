#include <string>
#include "DamageNumber.h"

namespace
{
	// 表示するフレーム数
	constexpr int LIFE_FRAME = 60;

	// このフレームから薄くなり始める
	constexpr int FADE_START_FRAME = 35;

	// 1フレームで上に動く量
	constexpr float RISE_SPEED = 1.5f;

	// 不透明のときのアルファ値
	constexpr int MAX_ALPHA = 255;

	// ふつうの文字の色
	const unsigned int NORMAL_TEXT_COLOR = GetColor(255, 255, 255);

	// 傷口に当たったときの文字の色
	const unsigned int WOUND_TEXT_COLOR = GetColor(255, 150, 40);

	// 文字のふちの色
	const unsigned int EDGE_COLOR = GetColor(0, 0, 0);

	// 画面の奥行きの範囲
	constexpr float SCREEN_Z_MIN = 0.0f;
	constexpr float SCREEN_Z_MAX = 1.0f;
}

DamageNumber::DamageNumber(const VECTOR& worldPos, int damage, float offsetX, bool isWoundHit)
	:
	worldPos_(worldPos),
	damage_(damage),
	offsetX_(offsetX),
	frame_(0),
	isWoundHit_(isWoundHit)
{
}

DamageNumber::~DamageNumber(void)
{
}

void DamageNumber::Update(void)
{
	frame_++;

	// 少しずつ上に浮かせる
	worldPos_.y += RISE_SPEED;
}

void DamageNumber::Draw(int fontHandle) const
{
	// ワールド座標を画面の座標に変える
	VECTOR screenPos = ConvWorldPosToScreenPos(worldPos_);

	// カメラの後ろなど、画面に映らない位置なら描かない
	if (screenPos.z < SCREEN_Z_MIN || screenPos.z > SCREEN_Z_MAX) return;

	// 後半で薄くしていく
	int alpha = MAX_ALPHA;
	if (frame_ > FADE_START_FRAME)
	{
		// 薄くなる区間の中で、どこまで進んだか(0.0～1.0)
		float fadeProgress = static_cast<float>(frame_ - FADE_START_FRAME) / (LIFE_FRAME - FADE_START_FRAME);
		alpha = static_cast<int>(MAX_ALPHA * (1.0f - fadeProgress));
	}

	// 表示する文字
	std::string damageText = std::to_string(damage_);

	// 文字の幅(真ん中そろえにするため)
	int textWidth = GetDrawStringWidthToHandle(damageText.c_str(), static_cast<int>(damageText.size()), fontHandle);

	// 描く位置(左上)
	int drawX = static_cast<int>(screenPos.x + offsetX_) - textWidth / 2;
	int drawY = static_cast<int>(screenPos.y);

	// 傷口に当たったときはオレンジ、ふつうは白
	unsigned int textColor = NORMAL_TEXT_COLOR;
	if (isWoundHit_)
	{
		textColor = WOUND_TEXT_COLOR;
	}

	SetDrawBlendMode(DX_BLENDMODE_ALPHA, alpha);
	DrawStringToHandle(drawX, drawY, damageText.c_str(), textColor, fontHandle, EDGE_COLOR);
	SetDrawBlendMode(DX_BLENDMODE_NOBLEND, 0);
}

bool DamageNumber::IsEnd(void) const
{
	return frame_ >= LIFE_FRAME;
}