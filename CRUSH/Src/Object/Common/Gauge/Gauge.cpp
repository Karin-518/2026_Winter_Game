#include "../../../Common/Math/Math.h"

#include "Gauge.h"

Gauge::Gauge(void)
	:
	posX_(0),
	posY_(0),
	width_(0),
	height_(0),
	rate_(0.0f)
{
}

Gauge::~Gauge(void)
{
}

void Gauge::Init(void)
{
}

void Gauge::Load(void)
{
}

void Gauge::LoadEnd(void)
{
}

void Gauge::Update(int current, int max)
{
	// Å‘å’l‚ª0ˆÈ‰º‚¾‚ÆŠ„‚èZ‚Å‚«‚È‚¢‚Ì‚Å‹ó‚É‚·‚é
	if (max <= 0)
	{
		rate_ = 0.0f;
		return;
	}

	rate_ = static_cast<float>(current) / static_cast<float>(max);

	// 0.0`1.0 ‚Ì”ÍˆÍ‚Éû‚ß‚é
	if (rate_ < 0.0f) rate_ = 0.0f;
	if (rate_ > 1.0f) rate_ = 1.0f;
}

void Gauge::Draw(void)
{
}

void Gauge::Release(void)
{
}