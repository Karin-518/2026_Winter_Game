#include <algorithm>
#include "../../../../Effect/EffectManager.h"
#include "../../../Common/AnimationController/AnimationController.h"
#include "../Boss.h"

#include "BossRushAction.h"

namespace
{
	// 1フレームで進む距離
	constexpr float CHARGE_SPEED = 20.0f;

	// プレイヤーの位置から走り抜ける距離
	constexpr float OVERSHOOT_DISTANCE = 500.0f;

	// 壁に引っかかったときの時間切れ
	constexpr int CHARGE_MAX_FRAME = 120;

	// 走りアニメに切り替えるときのブレンド
	constexpr float CHARGE_BLEND_FRAME = 5.0f;
}

BossRushAction::BossRushAction(void)
	:
	chargeDistance_(0.0f),
	movedDistance_(0.0f),
	chargeFrame_(0)
{
}

BossRushAction::~BossRushAction(void)
{
}

void BossRushAction::OnWindupStart(Boss& owner)
{
	EffectManager::GetInstance()->Play(EFFECT_ID::RUSH_DUST, owner.GetPos());
}

void BossRushAction::UpdateWindup(Boss& owner)
{
	// 溜めの間はプレイヤーを向き続ける
	owner.FacePlayer();
}

void BossRushAction::OnActiveStart(Boss& owner)
{
	// ここで方向と距離を決めて、以降は追いかけない
	owner.FacePlayer();
	chargeDistance_ = owner.CalcDistanceToPlayer() + OVERSHOOT_DISTANCE;

	// 移動範囲の端で止まるように、走る距離を縮める
	chargeDistance_ = (std::min)(chargeDistance_, owner.CalcMovableDistance(owner.GetMoveDir()));

	movedDistance_ = 0.0f;
	chargeFrame_ = 0;

	// 走りアニメを再生
	AnimationController::PlayParam playParam;
	playParam.isLoop = true;
	playParam.isForce = true;
	playParam.blendFrame = CHARGE_BLEND_FRAME;
	owner.GetAnimationController()->Play(static_cast<int>(Boss::ANIM_TYPE::RUN), playParam);
}

bool BossRushAction::UpdateActive(Boss& owner)
{
	chargeFrame_++;

	// moveDir_の方向へ進む
	owner.MoveByDir(CHARGE_SPEED);
	movedDistance_ += CHARGE_SPEED;

	// 走り切ったら終わり
	if (movedDistance_ >= chargeDistance_) return true;

	// 壁に引っかかったときの時間切れ
	if (chargeFrame_ >= CHARGE_MAX_FRAME) return true;

	return false;
}

SOUND_ID BossRushAction::GetSignSoundID(void) const
{
	return SOUND_ID::SE_BOSS_RUSH_SIGN;
}

SOUND_ID BossRushAction::GetAttackSoundID(void) const
{
	return SOUND_ID::SE_BOSS_RUSH;
}