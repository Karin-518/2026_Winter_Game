#include <algorithm>
#include "DamageNumberManager.h"

namespace
{
	// フォントの名前(PCに入っているフォント)
	const char* FONT_NAME = "Impact";

	// 文字の大きさ
	constexpr int FONT_SIZE = 20;

	// 文字の太さ
	constexpr int FONT_THICK = 3;

	// ふちの太さ
	constexpr int FONT_EDGE_SIZE = 1;

	// 左右にずらす量の最大(画面のピクセル)
	constexpr int OFFSET_X_MAX = 30;
}

DamageNumberManager::DamageNumberManager(void)
	:
	numbers_(),
	fontHandle_(-1)
{
}

DamageNumberManager::~DamageNumberManager(void)
{
}

void DamageNumberManager::Init(void)
{
	// もう作ってあれば作り直さない
	if (fontHandle_ != -1) return;

	fontHandle_ = CreateFontToHandle(
		FONT_NAME, FONT_SIZE, FONT_THICK,
		DX_FONTTYPE_ANTIALIASING_EDGE_8X8, -1, FONT_EDGE_SIZE);
}

void DamageNumberManager::Update(void)
{
	for (DamageNumber& number : numbers_)
	{
		number.Update();
	}

	// 表示し終わった数字を消す
	numbers_.erase(
		std::remove_if(numbers_.begin(), numbers_.end(),
			[](const DamageNumber& number) { return number.IsEnd(); }),
		numbers_.end());
}

void DamageNumberManager::Draw(void) const
{
	for (const DamageNumber& number : numbers_)
	{
		number.Draw(fontHandle_);
	}
}

void DamageNumberManager::Release(void)
{
	numbers_.clear();

	if (fontHandle_ != -1)
	{
		DeleteFontToHandle(fontHandle_);
		fontHandle_ = -1;
	}
}

void DamageNumberManager::Spawn(const VECTOR& worldPos, int damage, bool isWoundHit)
{
	// 左右に少しずらして、続けて当たっても数字が重ならないようにする
	float offsetX = static_cast<float>(GetRand(OFFSET_X_MAX * 2) - OFFSET_X_MAX);

	numbers_.emplace_back(worldPos, damage, offsetX, isWoundHit);
}