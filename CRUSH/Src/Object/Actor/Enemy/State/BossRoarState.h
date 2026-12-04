#pragma once
#include "../../../Common/State/StateBase.h"
#include "BossState.h"

class Boss;

class BossRoarState : public StateBase<Boss, BOSS_STATE>
{
public:

	// 吠えるアニメを再生
	void Enter(Boss& owner) override;

	// 口を開けたら怒り始め、アニメが終わったら待機へ
	BOSS_STATE Update(Boss& owner) override;

private:

	// もう怒り始めたか
	bool isRageStarted_ = false;
};
