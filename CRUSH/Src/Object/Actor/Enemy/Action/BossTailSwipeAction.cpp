#include "../../../Common/AnimationController/AnimationController.h"
#include "../Boss.h"

#include "BossTailSwipeAction.h"

BossTailSwipeAction::BossTailSwipeAction(void)
{
}

BossTailSwipeAction::~BossTailSwipeAction(void)
{
}

void BossTailSwipeAction::UpdateWindup(Boss& owner)
{
	// 溜めの間はプレイヤーを向き続ける
	owner.FacePlayer();
}

bool BossTailSwipeAction::UpdateActive(Boss& owner)
{
	// アニメが最後まで再生されたら、攻撃本体を終える
	return owner.GetAnimationController()->IsEnd();
}

SOUND_ID BossTailSwipeAction::GetSignSoundID(void) const
{
	return SOUND_ID::SE_BOSS_TAILSWIPE_SIGN;
}

SOUND_ID BossTailSwipeAction::GetAttackSoundID(void) const
{
	return SOUND_ID::SE_BOSS_TAILSWIPE;
}