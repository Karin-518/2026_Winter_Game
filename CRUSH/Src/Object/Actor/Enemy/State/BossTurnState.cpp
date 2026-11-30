#include <cmath>
#include "../../../Common/AnimationController/AnimationController.h"
#include "../Boss.h"

#include "BossTurnState.h"

namespace
{
	// これより小さい角度なら旋回しない
	constexpr float MIN_TURN_DEG = 1.0f;

	// 旋回アニメへのブレンドフレーム
	constexpr float TURN_BLEND_FRAME = 10.0f;

	// 旋回アニメを再生し直す回数の上限
	constexpr int MAX_REPLAY_COUNT = 3;
}

void BossTurnState::Enter(Boss& owner)
{
	isTurning_ = true;
	replayCount_ = 0;

	// 回す角度を決める
	float turnRad = owner.CalcTurnRadToPlayer();

	// ほとんど回らなくていいなら、旋回しない
	if (fabsf(turnRad) < Math::Deg2Rad(MIN_TURN_DEG))
	{
		isTurning_ = false;
		return;
	}

	// 回る量は大きさ、回る向きは符号に分けて持つ
	remainRad_ = fabsf(turnRad);
	turnSign_ = 1.0f;
	if (turnRad < 0.0f)
	{
		turnSign_ = -1.0f;
	}

	PlayTurnAnim(owner, TURN_BLEND_FRAME);
}

BOSS_STATE BossTurnState::Update(Boss& owner)
{
	// 振り向かないなら、即攻撃に移る
	if (!isTurning_) return BOSS_STATE::ATTACK;

	// このフレームでアニメが回した分
	float addRad = CalcAnimAddRad(owner);

	// 残りの角度に届いたら、アニメの途中でも旋回を終える
	if (addRad >= remainRad_) return FinishTurn(owner);

	// アニメが回した分だけ、ボスの向きも回す
	owner.RotateMoveDir(addRad * turnSign_);
	owner.SnapAngleToMoveDir();
	remainRad_ -= addRad;

	// アニメが終わっていなければ、続ける
	if (!owner.GetAnimationController()->IsEnd()) return BOSS_STATE::NONE;

	// 再生し直しすぎたら、残りをまとめて回して終える
	if (replayCount_ >= MAX_REPLAY_COUNT) return FinishTurn(owner);

	// まだ向き直っていないので、もう一度頭から再生する
	replayCount_++;
	PlayTurnAnim(owner, 0.0f);

	// 何もなければ、切り替えない
	return BOSS_STATE::NONE;
}

void BossTurnState::PlayTurnAnim(Boss& owner, float blendFrame)
{
	// 左回りのアニメを基本にして、右回りなら右のアニメにする
	int turnAnim = static_cast<int>(Boss::ANIM_TYPE::TURNLEFT);
	if (turnSign_ > 0.0f)
	{
		turnAnim = static_cast<int>(Boss::ANIM_TYPE::TURNRIGHT);
	}

	AnimationController::PlayParam playParam;
	playParam.isLoop = false;
	playParam.blendFrame = blendFrame;
	playParam.isForce = true;
	owner.GetAnimationController()->Play(turnAnim, playParam);

	prevAnimRad_ = 0.0f;
}

float BossTurnState::CalcAnimAddRad(Boss& owner)
{
	// 再生を始めてから、アニメが腰を回した角度
	float nowAnimRad = owner.GetAnimTurnRad();

	// 前のフレームからの差
	float addRad = fabsf(nowAnimRad - prevAnimRad_);

	prevAnimRad_ = nowAnimRad;

	return addRad;
}

BOSS_STATE BossTurnState::FinishTurn(Boss& owner)
{
	// 残りの角度だけ回して、ぴったりプレイヤーに向ける
	owner.RotateMoveDir(remainRad_ * turnSign_);
	owner.SnapAngleToMoveDir();
	remainRad_ = 0.0f;

	return BOSS_STATE::ATTACK;
}