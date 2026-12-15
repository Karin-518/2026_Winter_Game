#include "../../../../Input/InputManager.h"
#include "../../../../Effect/EffectManager.h"
#include "../../../../Audio/AudioManager.h"
#include "../../../Common/AnimationController/AnimationController.h"
#include "../../../Common/Attack/AttackParam.h"
#include "../../../Common/CameraShake/CameraShake.h"
#include "../Player.h"

#include "PlayerAttackState.h"

namespace
{
	// 先行入力を受け付け始める、アニメの進み具合（0.0〜1.0）
	constexpr float BUFFER_START_RATE = 0.0f;

	// 三段目の攻撃が地面に触れるところ
	constexpr float ATTACK_3_DUST_ANIM_RATE = 0.6f;

	// カメラシェイクのパワー
	constexpr float SHAKE_POWER = 10.0f;

	// カメラシェイクのフレーム数
	constexpr int SHAKE_FRAME = 60;
}

void PlayerAttackState::Enter(Player& owner)
{
	Start(owner, PLAYER_ATTACK_ID::SLASH_1);

	isGroundImpact_ = false;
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

	// ATTACK_3_DUST_ANIM_RATEより小さいならreturn
	if (attackId_ != PLAYER_ATTACK_ID::SLASH_3) return PLAYER_STATE::NONE;
	if (isGroundImpact_) return PLAYER_STATE::NONE;
	if (owner.GetAnimationController()->GetRate() < ATTACK_3_DUST_ANIM_RATE) return PLAYER_STATE::NONE;

	// 剣の刃先が当たる地面にエフェクトを出す
	EffectManager::GetInstance()->Play(EFFECT_ID::GROUND_IMPACT, owner.GetWeapon().GetBladeTipPos());
	AudioManager::GetInstance()->PlaySE(SOUND_ID::SE_PLAYER_GROUND_IMPACT);
	owner.GetCameraShake()->Start(SHAKE_POWER, SHAKE_FRAME);
	InputManager::GetInstance()->StartPadVibration(200, 200);

	isGroundImpact_ = true;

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
