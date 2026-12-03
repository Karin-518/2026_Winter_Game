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

	// あと何ラジアン回すか
	float remainRad_ = 0.0f;

	// 回る向き
	float turnSign_ = 1.0f;

	// 前のフレームまでに、今のアニメが腰を回した角度
	float prevAnimRad_ = 0.0f;

	// 旋回アニメを頭から再生し直した回数
	int replayCount_ = 0;

	// 今のプレイヤーへの角度を決めて旋回アニメを始める（回らなくていいなら false）
	bool StartTurn(Boss& owner, float blendFrame);

	// 回る向きに合った旋回アニメを再生する
	void PlayTurnAnim(Boss& owner, float blendFrame);

	// このフレームでアニメが腰を回した角度
	float CalcAnimAddRad(Boss& owner);

	// 残りの角度をまとめて回し、正面にいなければもう一度旋回する
	BOSS_STATE FinishTurn(Boss& owner);
};