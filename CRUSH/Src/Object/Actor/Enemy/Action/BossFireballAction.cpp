#include "../../../../Audio/AudioManager.h"
#include "../../../Common/AnimationController/AnimationController.h"
#include "../Boss.h"

#include "BossFireballAction.h"

namespace
{
	// 火の玉を撃つ、アニメの進み具合（0.0 = 最初、1.0 = 最後）
	// 地上は溜めから同じアニメが流れているので、0.0 なら攻撃本体に入った瞬間に撃つ
	constexpr float SHOOT_ANIM_RATE = 0.0f;
}

BossFireballAction::BossFireballAction(void)
	:
	isShot_(false)
{
}

BossFireballAction::~BossFireballAction(void)
{
}

void BossFireballAction::OnWindupStart(Boss& owner)
{
	// 予備動作の間、口に炎を出しておく（撃つ瞬間に消える）
	owner.StartMouthFire(EFFECT_ID::MOUTH_FIRE_GROUND);
}

void BossFireballAction::UpdateWindup(Boss& owner)
{
	// 溜めの間はプレイヤーを向き続ける
	owner.FacePlayer();
}

void BossFireballAction::OnActiveStart(Boss& owner)
{
	owner.FacePlayer();

	// 攻撃のたびに撃ち直せるようにする
	isShot_ = false;

	TryShoot(owner);
}

bool BossFireballAction::UpdateActive(Boss& owner)
{
	TryShoot(owner);

	// アニメが最後まで再生されたら、攻撃本体を終える
	return owner.GetAnimationController()->IsEnd();
}

void BossFireballAction::TryShoot(Boss& owner)
{
	// 1回の攻撃で撃つのは1発だけ
	if (isShot_) return;

	// 撃つところまでアニメが進んでいなければ待つ（最後まで来たら必ず撃つ）
	AnimationController* anim = owner.GetAnimationController();
	if (anim->GetRate() < SHOOT_ANIM_RATE && !anim->IsEnd()) return;

	owner.ShootFireball();
	isShot_ = true;

	// 火の玉は当たり判定を使わないので、撃った瞬間に攻撃本体の音を鳴らす
	AudioManager::GetInstance()->PlaySE(GetAttackSoundID());
}

SOUND_ID BossFireballAction::GetSignSoundID(void) const
{
    return SOUND_ID::SE_BOSS_FIREBALL_SIGN;
}

SOUND_ID BossFireballAction::GetAttackSoundID(void) const
{
	return SOUND_ID::SE_BOSS_BREATH;
}