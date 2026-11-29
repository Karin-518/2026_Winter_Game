#pragma once
#include "../../../Common/State/StateBase.h"
#include "BossState.h"

class Boss;

class BossTurnState : public StateBase<Boss, BOSS_STATE>
{
public:

	void Enter(Boss& owner) override;

	BOSS_STATE Update(Boss& owner) override;

private:

	// 振り向くかどうか
	bool isTurning_ = true;
};