#pragma once
#include "BossAttackAction.h"


class BossFlyFireAction : public BossAttackAction
{
public:

	// コンストラクタ
	BossFlyFireAction(void);

	// デストラクタ
	~BossFlyFireAction(void) override;

	// 溜めに入ったとき
	void OnWindupStart(Boss& owner) override;

	// 溜め中
	void UpdateWindup(Boss& owner) override;

	// 攻撃本体に入ったとき
	void OnActiveStart(Boss& owner) override;

	// 攻撃本体の間
	bool UpdateActive(Boss& owner) override;

	// 隙に入った時
	void OnRecoveryStart(Boss& owner) override;

	// 隙の間
	void UpdateRecovery(Boss& owner) override;

	SOUND_ID GetSignSoundID(void) const override;
	SOUND_ID GetAttackSoundID(void) const override;

private:

	// この攻撃で、もう火の玉を撃ったか
	bool isShot_;

	// 着地の土煙を出したか
	bool isLanded_;

	// 飛び立ちの土煙を出したか
	bool isTakeoff_;

	// アニメが撃つところまで進んでいたら撃つ
	void TryShoot(Boss& owner);
};