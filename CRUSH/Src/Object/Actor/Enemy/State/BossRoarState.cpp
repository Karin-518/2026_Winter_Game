#include "../../../Common/AnimationController/AnimationController.h"
#include "../Boss.h"

#include "BossRoarState.h"

namespace
{
	// 吠えるアニメに切り替えるときのブレンドフレーム数
	constexpr int ROAR_BLEND_FRAME = 10;

	// 怒り始める（咆哮の音を鳴らす）、アニメの進み具合（0.0 = 最初、1.0 = 最後）
	// 口を大きく開けるところに合わせる（仮の値）
	constexpr float ROAR_START_ANIM_RATE = 0.3f;
}

void BossRoarState::Enter(Boss& owner)
{
	isRageStarted_ = false;

	// 吠え始めたので、予定は消す
	owner.ClearRoarPending();

	// 溜め中にアニメの速さを変えていても、元の速さに戻す
	owner.GetAnimationController()->ChangeSpeedForFrame(1.0f, 0);

	// 吠えるアニメを1回だけ再生
	AnimationController::PlayParam playParam;
	playParam.isLoop = false;
	playParam.blendFrame = ROAR_BLEND_FRAME;
	playParam.isForce = true;
	owner.GetAnimationController()->Play(static_cast<int>(Boss::ANIM_TYPE::ROAR), playParam);
}

BOSS_STATE BossRoarState::Update(Boss& owner)
{
	AnimationController* anim = owner.GetAnimationController();

	// 口を開けたところで怒り始める（咆哮の音もここで鳴る）
	if (!isRageStarted_ && (anim->GetRate() >= ROAR_START_ANIM_RATE || anim->IsEnd()))
	{
		isRageStarted_ = true;
		owner.StartRage();
	}

	// アニメが終わるまで待つ
	if (!anim->IsEnd()) return BOSS_STATE::NONE;

	return BOSS_STATE::IDLE;
}
