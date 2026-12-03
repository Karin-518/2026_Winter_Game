#pragma once
#include <functional>
#include "../Gauge/Gauge.h"

class Health
{
public:

	// コンストラクタ
	Health(void);

	// デストラクタ
	~Health(void) = default;

	// 初期化
	void Init(int maxHp);

	// 更新
	void Update(void);
	
	// ダメージを与える
	bool Damage(int damage);

	// 無敵にする
	void SetInvincible(int frame);

	// 無敵中か
	bool IsInvincible(void) const { return invincibleFrame_ > 0; }

	// HPの取得
	int GetHp(void) const { return static_cast<int>(hpGauge_.GetValue()); }

	// 最大HPの取得
	int GetMaxHp(void) const { return static_cast<int>(hpGauge_.GetMax()); }

	// HPゲージの取得
	const Gauge& GetHpGauge(void) const { return hpGauge_; }

	// 無敵の残りフレームの取得
	int GetInvincibleFrame(void) const { return invincibleFrame_; }

	// 通知の登録
	void SetOnDead(std::function<void(void)> func) { onDead_ = func; }

	// 死亡したか確認
	bool IsDead(void) const { return hpGauge_.IsEmpty(); }

private:

	// HPの値を管理するゲージ
	Gauge hpGauge_;

	// 無敵の残りフレーム
	int invincibleFrame_;

	// HPが0になったときの通知先
	std::function<void(void)> onDead_;

	// 登録されていれば呼ぶ
	void Notify(const std::function<void(void)>& func) const;
};