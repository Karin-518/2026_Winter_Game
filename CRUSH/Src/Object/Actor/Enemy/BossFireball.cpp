#include "../../../Common/Math/Math.h"
#include "../../../Effect/EffectManager.h"
#include "../../../Audio/AudioManager.h"
#include "../../Common/Attack/AttackParam.h"

#include "BossFireball.h"

namespace
{
	// 移動速度
	constexpr float SPEED = 55.0f;

	// 半径
	constexpr float RADIUS = 90.0f;

	// 消えるまでのフレーム数
	constexpr int LIFE_FRAME = 60;

	// デバッグ表示の球の分割数
	constexpr int DEBUG_SPHERE_DIV_NUM = 8;

	// デバッグ表示の色
	constexpr unsigned int DEBUG_COLOR = 0xff8000;

	// 地面の高さ
	constexpr float GROUND_HEIGHT = 0.0f;
}

BossFireball::BossFireball(const VECTOR& startPos, const VECTOR& moveDir, const AttackParam& param)
	:
	pos_(startPos),
	moveDir_({}),
	speed_(SPEED),
	radius_(RADIUS),
	damage_(param.damage),
	reaction_(param.reaction),
	knockbackSpeed_(param.knockbackSpeed),
	knockbackSideRate_(param.knockbackSideRate),
	knockbackSide_(param.knockbackSide),
	lifeFrame_(LIFE_FRAME),
	isAlive_(true),
	fireEffectHandle_(-1)
{
	// 向きがなければ、すぐ消す
	if (Math::EqualsVZero(moveDir))
	{
		isAlive_ = false;
		return;
	}
	moveDir_ = VNorm(moveDir);

	// 飛んでいる間のエフェクトを出す
	fireEffectHandle_ = EffectManager::GetInstance()->Play(EFFECT_ID::FIREBALL, pos_);
}

BossFireball::~BossFireball(void)
{
	// 飛んでいる途中で消されたときは、エフェクトも止める
	EffectManager* effectManager = EffectManager::GetInstance();
	if (effectManager == nullptr) return;
	effectManager->Stop(fireEffectHandle_);
}

void BossFireball::Update(void)
{
	// 消えていたら何もしない
	if (!isAlive_) return;

	// 移動させる
	VECTOR moveAmount = VScale(moveDir_, speed_);
	pos_ = VAdd(pos_, moveAmount);

	// エフェクトを弾についていかせる
	EffectManager::GetInstance()->SetPos(fireEffectHandle_, pos_);

	// 地面より下に行ったら、地面の高さで爆発する
	if (pos_.y < GROUND_HEIGHT)
	{
		pos_.y = GROUND_HEIGHT;
		Die(true);
		return;
	}

	// 寿命を減らす
	lifeFrame_--;

	// 寿命が残っていれば、まだ飛ばす
	if (lifeFrame_ > 0) return;

	// 寿命が切れたら、爆発せずに消える
	Die(false);
}

void BossFireball::Draw(void) const
{
	// 消えていたら何もしない
	if (!isAlive_) return;

#ifdef _DEBUG
	// 当たり判定の大きさ
	DrawSphere3D(pos_, radius_, DEBUG_SPHERE_DIV_NUM, DEBUG_COLOR, DEBUG_COLOR, false);
#endif
}

void BossFireball::OnHit(void)
{
	// 当たったら爆発して消える
	Die(true);
}

void BossFireball::Die(bool isExplode)
{
	// 二重に消さない
	if (!isAlive_) return;
	isAlive_ = false;

	// 飛んでいる間のエフェクトを止める
	EffectManager* effectManager = EffectManager::GetInstance();
	effectManager->Stop(fireEffectHandle_);
	fireEffectHandle_ = -1;

	// 爆発する
	if (!isExplode) return;
	effectManager->Play(EFFECT_ID::EXPLOSION, pos_);
	AudioManager::GetInstance()->PlaySE(SOUND_ID::SE_BOSS_EXPLOSION);
}
