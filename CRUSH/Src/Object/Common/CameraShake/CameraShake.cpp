#include "../../../Common/Math/Math.h"
#include "CameraShake.h"

namespace
{
	constexpr int RANDOM_RANGE = 2000;

	constexpr int RANDOM_SCALE = 1000;
}

CameraShake::CameraShake(void)
	:
	remainFrame_(0),
	totalFrame_(0),
	offset_({}),
	power_(0.0f)
{
}

CameraShake::~CameraShake(void)
{
}

void CameraShake::Update(void)
{
	// 揺れていなければ、ずれを0にして終わる
	if (remainFrame_ <= 0)
	{
		offset_ = Math::VECTOR_ZERO;
		return;
	}

	remainFrame_--;

	// 残りの割合
	float remainRate = static_cast<float>(remainFrame_) / static_cast<float>(totalFrame_);

	// 今の強さを出す
	float currentPower = power_ * remainRate;

	float randomValue = static_cast<float>(GetRand(RANDOM_RANGE));
	randomValue /= RANDOM_SCALE;
	randomValue -= 1.0f;
	float offset = randomValue * currentPower;
	offset_ = { 0.0f, offset, 0.0f };
}

void CameraShake::Start(float power, int frame)
{
	// 揺れている最中で、今の揺れよりも弱いなら無視する
	if (remainFrame_ > 0 && power_ > power) return;

	power_ = power;
	remainFrame_ = frame;
	totalFrame_ = frame;
}