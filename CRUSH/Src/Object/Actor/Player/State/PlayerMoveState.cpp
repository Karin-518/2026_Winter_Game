#include "../../../../Input/InputManager.h"
#include "../../../../Effect/EffectManager.h"
#include "../../../Common/AnimationController/AnimationController.h"
#include "../Player.h"
#include "PlayerMoveState.h"

namespace
{
	// 走り移動速度
	constexpr float RUN_POW = 8.0f;

	// ダッシュ移動速度
	constexpr float SPRINT_POW = 12.0f;

	// ブレンドフレーム数
	constexpr float  BLEND_FRAME = 10.0f;
}

void PlayerMoveState::Enter(Player& owner)
{
	// 走るアニメーションの再生
	owner.GetAnimationController()->Play(static_cast<int>(Player::ANIM_TYPE::RUN));
}

PLAYER_STATE PlayerMoveState::Update(Player& owner)
{
	// 攻撃入力があれば、攻撃ステートに切り替え
	if (InputManager::GetInstance()->IsActionDown(INPUT_INFO::ACTION::ATTACK))
	{
		return PLAYER_STATE::ATTACK;
	}

	// 回避入力があり、スタミナを使える状態なら、回避ステートに切り替え
	if (InputManager::GetInstance()->IsActionDown(INPUT_INFO::ACTION::DODGE)
		&& owner.CanUseStamina())
	{
		return PLAYER_STATE::DODGE;
	}

	// 移動入力がなければ、待機ステートに切り替え
	if (!InputManager::GetInstance()->IsAction(INPUT_INFO::ACTION::MOVE_UP) &&
		!InputManager::GetInstance()->IsAction(INPUT_INFO::ACTION::MOVE_DOWN) &&
		!InputManager::GetInstance()->IsAction(INPUT_INFO::ACTION::MOVE_LEFT) &&
		!InputManager::GetInstance()->IsAction(INPUT_INFO::ACTION::MOVE_RIGHT))
	{
		return PLAYER_STATE::IDLE;
	}
	
	// 走りをデフォルトにしておく
	Player::ANIM_TYPE anim = Player::ANIM_TYPE::RUN;
	float pow = RUN_POW;

	// ダッシュ入力があれば、移動速度を上げる
	if (InputManager::GetInstance()->IsAction(INPUT_INFO::ACTION::SPRINT)
		&& owner.CanUseStamina())
	{
		anim = Player::ANIM_TYPE::SPRINT;
		pow = SPRINT_POW;
		owner.ConsumeSprintStamina();
		//EffectManager::GetInstance()->Play(EFFECT_ID::PLAYER_DASH_DUST, owner.GetPos());
	}

	// アニメーションの再生と移動
	AnimationController::PlayParam playParam;
	playParam.blendFrame = BLEND_FRAME;
	owner.GetAnimationController()->Play(static_cast<int>(anim), playParam);
	owner.MoveByInput(pow);

	// 何もなければ、切り替えない
	return PLAYER_STATE::NONE;
}