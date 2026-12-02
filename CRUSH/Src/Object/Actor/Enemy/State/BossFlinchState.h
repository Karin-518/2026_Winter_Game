#pragma once
#include "../../../Common/State/StateBase.h"
#include "BossState.h"

class Boss;

class BossFlinchState : public StateBase<Boss, BOSS_STATE>
{
public:

	// 怯みアニメを再生
	void Enter(Boss& owner) override;

	// 怯みアニメと、その後の待ち時間が終わったら待機へ
	BOSS_STATE Update(Boss& owner) override;

	// 怯みゲージと傷口を戻す
	void Exit(Boss& owner) override;

private:

	// 怯みに入ってからのフレーム数
	int frame_ = 0;

	// 怯みアニメが終わって、待ち時間に入ったか
	bool isHolding_ = false;
};
