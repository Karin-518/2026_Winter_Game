#include "../../../../Audio/AudioManager.h"
#include "../../../Common/AnimationController/AnimationController.h"
#include "../Boss.h"

#include "BossFlinchState.h"

namespace
{
	// 怯みアニメに切り替えるときのブレンドフレーム数
	constexpr int FLINCH_BLEND_FRAME = 5;

	// 怯み全体の長さ
	// アニメの方が長ければ、アニメが終わるまで待つ
	constexpr int FLINCH_TOTAL_FRAME = 300;

	// 待ち時間の待機アニメへのブレンドフレーム数
	constexpr int HOLD_BLEND_FRAME = 10;
}

void BossFlinchState::Enter(Boss& owner)
{
	frame_ = 0;
	isHolding_ = false;

	// 溜め中にアニメの速さを変えていても、元の速さに戻す
	owner.GetAnimationController()->ChangeSpeedForFrame(1.0f, 0);

	// 攻撃アニメの途中でも上書きして、怯みアニメを1回だけ再生
	AnimationController::PlayParam playParam;
	playParam.isLoop = false;
	playParam.blendFrame = FLINCH_BLEND_FRAME;
	playParam.isForce = true;
	owner.GetAnimationController()->Play(static_cast<int>(Boss::ANIM_TYPE::IMPACT_STRONG), playParam);

	AudioManager::GetInstance()->PlaySE(SOUND_ID::SE_BOSS_DAMAGE);
}

BOSS_STATE BossFlinchState::Update(Boss& owner)
{
	frame_++;

	// 怯みアニメが終わったら、待ち時間の間は待機アニメでその場にとどまる
	if (!isHolding_ && owner.GetAnimationController()->IsEnd())
	{
		isHolding_ = true;

		AnimationController::PlayParam playParam;
		playParam.isLoop = true;
		playParam.blendFrame = HOLD_BLEND_FRAME;
		playParam.isForce = true;
		owner.GetAnimationController()->Play(static_cast<int>(Boss::ANIM_TYPE::IDLE_3), playParam);
	}

	// 怯みアニメが終わっていなければ待つ
	if (!isHolding_) return BOSS_STATE::NONE;

	// 怯み全体の長さに達していなければ待つ
	if (frame_ < FLINCH_TOTAL_FRAME) return BOSS_STATE::NONE;

	return BOSS_STATE::IDLE;
}

void BossFlinchState::Exit(Boss& owner)
{
	// 怯みゲージを空にして、傷口を閉じる
	owner.EndFlinch();
}
