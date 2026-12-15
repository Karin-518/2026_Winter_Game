#include "../../../../Audio/AudioManager.h"
#include "../../../../Effect/EffectManager.h"
#include "../../../../Input/InputManager.h"
#include "../../../Common/AnimationController/AnimationController.h"
#include "../../../Common/CameraShake/CameraShake.h"
#include "../Boss.h"

#include "BossFlyFireAction.h"

namespace
{
	// 火の玉を撃つ、アニメの進み具合（0.0 = 最初、1.0 = 最後）
	// 空中の火を吐くアニメで、口を開いて吐くところに合わせる（仮の値）
	constexpr float SHOOT_ANIM_RATE = 0.3f;

	// 着地アニメで脚が地面につくところ
	constexpr float LAND_ANIM_RATE = 0.3f;

	// 飛び立ちアニメで地面に土煙が出そうなところ
	constexpr float TAKEOFF_DUST_ANIM_RATE = 0.5f;

	// カメラシェイクのパワー
	constexpr float SHAKE_POWER = 15.0f;

	// カメラシェイクのフレーム数
	constexpr int SHAKE_FRAME = 60;
}

BossFlyFireAction::BossFlyFireAction(void)
	:
	isShot_(false),
	isLanded_(false),
	isTakeoff_(false)
{
}

BossFlyFireAction::~BossFlyFireAction(void)
{
}

void BossFlyFireAction::OnWindupStart(Boss& owner)
{
	// 予備動作の間、口に炎を出しておく
	owner.StartMouthFire(EFFECT_ID::MOUTH_FIRE_FLY);

	isTakeoff_ = false;
}

void BossFlyFireAction::UpdateWindup(Boss& owner)
{
	// 溜めの間はプレイヤーを向き続ける
	owner.FacePlayer();

	if (isTakeoff_) return;

	// TAKEOFF_DUST_ANIM_RATEより小さいならreturn
	if (owner.GetAnimationController()->GetRate() < TAKEOFF_DUST_ANIM_RATE) return;

	EffectManager::GetInstance()->Play(EFFECT_ID::BOSS_TAKEOFF_DUST, owner.GetPos());
	isTakeoff_ = true;
}

void BossFlyFireAction::OnActiveStart(Boss& owner)
{
	owner.FacePlayer();

	// 攻撃のたびに撃ち直せるようにする
	isShot_ = false;

	TryShoot(owner);
}

bool BossFlyFireAction::UpdateActive(Boss& owner)
{
	TryShoot(owner);

	// アニメが最後まで再生されたら、攻撃本体を終える
	return owner.GetAnimationController()->IsEnd();
}

void BossFlyFireAction::OnRecoveryStart(Boss& owner)
{
	isLanded_ = false;
}

void BossFlyFireAction::UpdateRecovery(Boss& owner)
{
	// trueならreturn
	if (isLanded_) return;

	// LAND_ANIM_RATEより小さいならreturn
	if (owner.GetAnimationController()->GetRate() < LAND_ANIM_RATE) return;

	EffectManager::GetInstance()->Play(EFFECT_ID::BOSS_LAND_DUST, owner.GetPos());
	AudioManager::GetInstance()->PlaySE(SOUND_ID::SE_BOSS_LAND);
	InputManager::GetInstance()->StartPadVibration(400, 300);
	owner.GetCameraShake()->Start(SHAKE_POWER, SHAKE_FRAME);

	isLanded_ = true;
}

void BossFlyFireAction::TryShoot(Boss& owner)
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

SOUND_ID BossFlyFireAction::GetSignSoundID(void) const
{
	return SOUND_ID::SE_BOSS_FLYFIRE_SIGN;
}

SOUND_ID BossFlyFireAction::GetAttackSoundID(void) const
{
	return SOUND_ID::SE_BOSS_BREATH;
}
