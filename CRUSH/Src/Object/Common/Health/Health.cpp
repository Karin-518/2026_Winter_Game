#include "Health.h"

Health::Health(void)
	:
	hpGauge_(),
	invincibleFrame_(0)
{
}

void Health::Init(int maxHp)
{
	// HPは満タンから始めて、自動では増減しない
	GaugeParam param;
	param.initValue = static_cast<float>(maxHp);
	param.max = static_cast<float>(maxHp);
	hpGauge_.Init(param);

	// ゲージが空になったら、死亡を通知する
	hpGauge_.SetOnEmpty([this]() { Notify(onDead_); });

	invincibleFrame_ = 0;
}

void Health::Update(void)
{
	if (invincibleFrame_ > 0)
	{
		invincibleFrame_--;
	}
}

bool Health::Damage(int damage)
{
	// 倒れている・無敵ならダメージを受けない
	if (IsDead() || IsInvincible()) return false;

	// HPを減らす
	hpGauge_.Sub(static_cast<float>(damage));

	return true;
}

void Health::SetInvincible(int frame)
{
	// 今残っている無敵時間のほうが長ければ上書きしない
	if (frame <= invincibleFrame_) return;

	invincibleFrame_ = frame;
}

void Health::Notify(const std::function<void(void)>& func) const
{
	if (func) { func(); }
}