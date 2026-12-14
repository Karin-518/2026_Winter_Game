#pragma once
#include "../../../Common/State/StateBase.h"
#include "../PlayerAttackType.h"
#include "PlayerState.h"

class Player;

class PlayerAttackState : public StateBase<Player, PLAYER_STATE>
{
public:

	void Enter(Player& owner) override;

	PLAYER_STATE Update(Player& owner) override;

	void Exit(Player& owner) override;

private:

	// 今出している攻撃
	PLAYER_ATTACK_ID attackId_ = PLAYER_ATTACK_ID::SLASH_1;

	// 次の攻撃の入力を受け付けたか（先行入力）
	bool isBuffered_ = false;

	// 地面のエフェクトを出したか
	bool isGroundImpact_ = false;

	// 攻撃を始める
	void Start(Player& owner, PLAYER_ATTACK_ID id);

	// 次の攻撃があるか
	bool HasNextAttack(void) const;

	// 次の攻撃へつなげられるか
	bool CanCombo(const Player& owner) const;
};
