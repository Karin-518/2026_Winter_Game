#pragma once
#include "BossAttackAction.h"

class BossBiteAction : public BossAttackAction
{
public:

	// コンストラクタ
	BossBiteAction(void);

	// デストラクタ
	~BossBiteAction(void) override;

	// 溜め中
	void UpdateWindup(Boss& owner) override;

	// 攻撃本体の間、舞フレーム呼ばれる
	bool UpdateActive(Boss& owner) override;

	SOUND_ID GetSignSoundID(void) const override;
	SOUND_ID GetAttackSoundID(void) const override;
};