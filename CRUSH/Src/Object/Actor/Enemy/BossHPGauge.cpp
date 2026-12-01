#include "BossHPGauge.h"

BossHPGauge::BossHPGauge(void)
{
}

BossHPGauge::~BossHPGauge(void)
{
}

void BossHPGauge::Init(void)
{
	posX_ = 200;
	posY_ = 600;
	width_ = 600;
	height_ = 16;
	rate_ = 1.0f;
}

void BossHPGauge::Load(void)
{
	frameHandle_ = LoadGraph("Data/Image/GameScene/Gauge/frame.png");
	handle_ = LoadGraph("Data/Image/GameScene/Gauge/redBar.png");
}

void BossHPGauge::LoadEnd(void)
{
	Init();
}

void BossHPGauge::Draw(void)
{
	int right = posX_ + width_;
	int bottom = posY_ + height_;

	// écÇËHPÇÃïù
	int hpWidth = static_cast<int>(width_ * rate_);

	// écÇËHP
	DrawExtendGraph(posX_, posY_, posX_ + hpWidth, bottom, handle_, true);

	// òg
	DrawBox(posX_, posY_, right, bottom, 0xffffff, FALSE);
}

void BossHPGauge::Release(void)
{
	DeleteGraph(frameHandle_);
	DeleteGraph(handle_);
}
