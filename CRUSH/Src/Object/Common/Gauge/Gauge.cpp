#include "Gauge.h"

Gauge::Gauge(void)
	:
	value_(0.0f),
	max_(0.0f),
	changePerFrame_(0.0f),
	waitFrame_(0),
	waitFrameMax_(0)
{
}

Gauge::~Gauge(void)
{
}

void Gauge::Init(const GaugeParam& param)
{
	max_ = param.max;
	changePerFrame_ = param.changePerFrame;
	waitFrameMax_ = param.waitFrameMax;
	waitFrame_ = 0;

	// 初期化では通知しないで、ChangeValueを通さずに入れる
	value_ = ClampValue(param.initValue);
}

void Gauge::Update(void)
{
	// 待ち時間中は増減しない
	if (waitFrame_ > 0)
	{
		waitFrame_--;
		return;
	}

	// 増減しない設定なら何もしない
	if (changePerFrame_ == 0.0f) return;

	ChangeValue(value_ + changePerFrame_);
}

void Gauge::Add(float amount)
{
	ChangeValue(value_ + amount);

	// 値が変わったので、増減をしばらく止める
	waitFrame_ = waitFrameMax_;
}

void Gauge::Sub(float amount)
{
	ChangeValue(value_ - amount);

	// 値が変わったので、増減をしばらく止める
	waitFrame_ = waitFrameMax_;
}

void Gauge::SetMax(float max)
{
	max_ = max;

	// 最大値が下がったときに、今の値がはみ出さないようにする
	ChangeValue(value_);
}

void Gauge::SetChangePerFrame(float changePerFrame)
{
	changePerFrame_ = changePerFrame;
}

float Gauge::GetRate(void) const
{
	// 最大値が0以下だと割り算できないので、空として扱う
	if (max_ <= 0.0f) return 0.0f;

	return value_ / max_;
}

void Gauge::ChangeValue(float newValue)
{
	// 変える前の状態を覚えておく
	bool wasFull = IsFull();
	bool wasEmpty = IsEmpty();

	value_ = ClampValue(newValue);

	if (!wasFull && IsFull())
	{
		Notify(onFull_);
	}

	if (!wasEmpty && IsEmpty())
	{
		Notify(onEmpty_);
	}
}

float Gauge::ClampValue(float value) const
{
	if (value < 0.0f) return 0.0f;
	if (value > max_) return max_;
	return value;
}

void Gauge::Notify(const std::function<void(void)>& func) const
{
	if (func) { func(); }
}