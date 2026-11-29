#include "../../../Common/AnimationController/AnimationController.h"
#include "../Boss.h"

#include "BossTurnState.h"

void BossTurnState::Enter(Boss& owner)
{
	isTurning_ = true;
	Boss::TARGET_SIDE side = owner.GetTargetSide();
	int turnAnim = -1;
	
	switch (side)
	{
	case Boss::TARGET_SIDE::LEFT:
		turnAnim = static_cast<int>(Boss::ANIM_TYPE::TURNLEFT);
		break;

	case Boss::TARGET_SIDE::RIGHT:
		turnAnim = static_cast<int>(Boss::ANIM_TYPE::TURNRIGHT);
		break;

	case Boss::TARGET_SIDE::BACK:
		turnAnim = static_cast<int>(Boss::ANIM_TYPE::TURNBACK);
		break;

	default:
		isTurning_ = false;
		return;
	}

	// 振り向きアニメーションを再生
	AnimationController::PlayParam playParam;
	playParam.isLoop = false;
	playParam.blendFrame = 10;
	playParam.isForce = true;
	owner.GetAnimationController()->Play(turnAnim, playParam);
}

BOSS_STATE BossTurnState::Update(Boss& owner)
{
	// 振り向かないなら、即攻撃に移る
	if (!isTurning_) return BOSS_STATE::ATTACK;

	if (owner.GetAnimationController()->IsEnd())
	{
		owner.FacePlayer();
		return BOSS_STATE::ATTACK;
	}

	// 何もなければ、切り替えない
	return BOSS_STATE::NONE;
}