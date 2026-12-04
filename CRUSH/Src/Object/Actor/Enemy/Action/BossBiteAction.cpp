#include "../../../Common/AnimationController/AnimationController.h"
#include "../Boss.h"

#include "BossBiteAction.h"

BossBiteAction::BossBiteAction(void)
{
}

BossBiteAction::~BossBiteAction(void)
{
}

void BossBiteAction::UpdateWindup(Boss& owner)
{
    // 溜めの間はプレイヤーを向き続ける
    owner.FacePlayer();
}

bool BossBiteAction::UpdateActive(Boss& owner)
{
    // アニメが最後まで再生されたら、攻撃本体を終える
    return owner.GetAnimationController()->IsEnd();
}

SOUND_ID BossBiteAction::GetSignSoundID(void) const
{
    return SOUND_ID::SE_BOSS_BITE_SIGN;
}

SOUND_ID BossBiteAction::GetAttackSoundID(void) const
{
    return SOUND_ID::SE_BOSS_BITE;
}