#include "../../../Common/AnimationController/AnimationController.h"
#include "../Boss.h"

#include "BossIdleState.h"

namespace
{
    // 待機時間
    constexpr int WAIT_FRAME = 20;
}

void BossIdleState::Enter(Boss& owner)
{
    // フレームの初期化
    frame_ = 0;

    // 怒り中の2回目の攻撃なら、待ち時間を飛ばしてすぐ攻撃を選び直す
    // （プレイヤーが倒れている間は、Updateで今までどおり待つ）
    if (owner.ConsumeSkipIdleWait())
    {
        frame_ = WAIT_FRAME;
    }

    // 待機アニメーションを再生
    owner.GetAnimationController()->Play(static_cast<int>(Boss::ANIM_TYPE::IDLE_1));
}

BOSS_STATE BossIdleState::Update(Boss& owner)
{
    // 怒りゲージが満タンになっていたら、攻撃を選ぶ前に吠える
    if (owner.IsRoarPending()) return BOSS_STATE::ROAR;

    // プレイヤーが倒れている間は、待ち時間を数え始めない
    if (owner.IsPlayerKnockedDown())
    {
        frame_ = 0;
        return BOSS_STATE::NONE;
    }

    frame_++;

    // 待機時間に達していなければ、待ち続ける
    if (frame_ < WAIT_FRAME) return BOSS_STATE::NONE;

    if (!owner.SelectAttack())
    {
        // 届く攻撃がなければ、もう一度待つ
        frame_ = 0;

        // 何もなければ、切り替えない
        return BOSS_STATE::NONE;
    }

    // プレイヤーが正面にいなければ振り向く
    if (owner.ShouldTurnToPlayer()) return BOSS_STATE::TURN;

    // プレイヤーが正面にいるなら、攻撃
    return BOSS_STATE::ATTACK;
}