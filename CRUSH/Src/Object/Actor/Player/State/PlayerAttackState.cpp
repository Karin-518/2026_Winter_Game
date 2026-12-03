#include "../../../../Input/InputManager.h"
#include "../../../Common/AnimationController/AnimationController.h"
#include "../../../Common/Attack/AttackParam.h"
#include "../Player.h"

#include "PlayerAttackState.h"

namespace
{
	// 先行入力を受け付け始める、アニメの進み具合（0.0〜1.0）
	constexpr float BUFFER_START_RATE = 0.0f;
}

void PlayerAttackState::Enter(Player& owner)
{
	Start(owner, PLAYER_ATTACK_ID::SLASH_1);
}

PLAYER_STATE PlayerAttackState::Update(Player& owner)
{
	AnimationController* anim = owner.GetAnimationController();

	// 攻撃中に攻撃入力があれば、次の攻撃の入力として覚えておく
	if (HasNextAttack() &&
		anim->GetRate() >= BUFFER_START_RATE &&
		InputManager::GetInstance()->IsActionDown(INPUT_INFO::ACTION::ATTACK))
	{
		isBuffered_ = true;
	}

	// 覚えておいた入力があり、つなげられるタイミングなら、次の攻撃へ
	if (isBuffered_ && CanCombo(owner))
	{
		int next = static_cast<int>(attackId_) + 1;
		Start(owner, static_cast<PLAYER_ATTACK_ID>(next));
		return PLAYER_STATE::NONE;
	}

	if (anim->IsEnd())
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

void PlayerAttackState::Start(Player& owner, PLAYER_ATTACK_ID id)
{
	// 1段目以外は、前の攻撃からつなぐ
	bool isCombo = id != PLAYER_ATTACK_ID::SLASH_1;

	attackId_ = id;
	isBuffered_ = false;

	owner.StartAttack(id, isCombo);
}

bool PlayerAttackState::HasNextAttack(void) const
{
	int next = static_cast<int>(attackId_) + 1;
	return next < static_cast<int>(PLAYER_ATTACK_ID::MAX);
}

bool PlayerAttackState::CanCombo(const Player& owner) const
{
	if (!HasNextAttack()) return false;

	// 今の攻撃の判定が全部終わってから、次の攻撃へつなぐ
	const AttackParam& param = owner.GetAttackParam(attackId_);

	float comboStart = 0.0f;
	for (const auto& volume : param.hitVolumes)
	{
		if (volume.activeEnd > comboStart) comboStart = volume.activeEnd;
	}

	return owner.GetAnimationController()->GetStep() >= comboStart;
}
