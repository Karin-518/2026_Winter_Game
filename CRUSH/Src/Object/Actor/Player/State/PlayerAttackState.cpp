#include "../../../Common/AnimationController/AnimationController.h"
#include "../../../Common/Attack/AttackParam.h"
#include "../Player.h"

#include "PlayerAttackState.h"

void PlayerAttackState::Enter(Player& owner)
{
	owner.StartAttack(PLAYER_ATTACK_ID::SLASH_1);
}

PLAYER_STATE PlayerAttackState::Update(Player& owner)
{
	if (owner.GetAnimationController()->IsEnd())
	{
		return PLAYER_STATE::IDLE;
	}

	// 何もなければ、切り替えない
	return PLAYER_STATE::NONE;
}

void PlayerAttackState::Exit(Player& owner)
{
	owner.EndAttack();
}