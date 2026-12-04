#pragma once
#include "BossAttackAction.h"

class BossTailSwipeAction : public BossAttackAction
{
public:

	// コンストラクタ
	BossTailSwipeAction(void);

	// デストラクタ
	~BossTailSwipeAction(void) override;

	// 溜め中
	void UpdateWindup(Boss& owner) override;

	// 攻撃本体の間
	bool UpdateActive(Boss& owner) override;

	SOUND_ID GetSignSoundID(void) const override;
	SOUND_ID GetAttackSoundID(void) const override;
};