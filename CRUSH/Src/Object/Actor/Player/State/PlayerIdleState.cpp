#include "../../../../Input/InputManager.h"
#include "../../../Common/AnimationController/AnimationController.h"
#include "../Player.h"

#include "PlayerIdleState.h"

void PlayerIdleState::Enter(Player& owner)
{
	// 待機アニメーションを再生
	owner.GetAnimationController()->Play(static_cast<int>(Player::ANIM_TYPE::IDLE));
}

PLAYER_STATE PlayerIdleState::Update(Player& owner)
{
	// 攻撃入力があれば、攻撃ステートに切り替え
	if (InputManager::GetInstance()->IsActionDown(INPUT_INFO::ACTION::ATTACK))
	{
		return PLAYER_STATE::ATTACK;
	}

	// 回避入力があり、スタミナを使える状態なら、回避ステートに切り替え
	if (InputManager::GetInstance()->IsActionDown(INPUT_INFO::ACTION::DODGE) &&
		owner.CanUseStamina())
	{
		return PLAYER_STATE::DODGE;
	}

	// 移動入力があれば、移動ステートに切り替え
	if (InputManager::GetInstance()->IsAction(INPUT_INFO::ACTION::MOVE_UP) ||
	   InputManager::GetInstance()->IsAction(INPUT_INFO::ACTION::MOVE_DOWN) ||
	   InputManager::GetInstance()->IsAction(INPUT_INFO::ACTION::MOVE_LEFT) ||
	   InputManager::GetInstance()->IsAction(INPUT_INFO::ACTION::MOVE_RIGHT))
	{
		return PLAYER_STATE::MOVE;
	}

	// 何もなければ、切り替えない
	return PLAYER_STATE::NONE;
}