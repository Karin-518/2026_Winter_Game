#pragma once
#include <DxLib.h>
#include "../../Common/Attack/HitReaction.h"

struct AttackParam;

class BossFireball
{
public:

	// コンストラクタ（ダメージや吹き飛ばしは、撃った攻撃のデータから取る）
	BossFireball(const VECTOR& startPos, const VECTOR& moveDir, const AttackParam& param);

	// デストラクタ
	~BossFireball(void);

	// 更新
	void Update(void);

	// 描画
	void Draw(void) const;

	// 生きているか
	bool IsAlive(void) const { return isAlive_; }

	// 座標の取得
	VECTOR GetPos(void) const { return pos_; }

	// 半径の取得
	float GetRadius(void) const { return radius_; }

	// ダメージを取得
	int GetDamage(void) const { return damage_; }

	// 当たった側の反応を取得
	HIT_REACTION GetReaction(void) const { return reaction_; }

	// 吹き飛ばす速さを取得
	float GetKnockbackSpeed(void) const { return knockbackSpeed_; }

	// 横に飛ばす割合を取得
	float GetKnockbackSideRate(void) const { return knockbackSideRate_; }

	// 横に飛ばす向きを取得
	KNOCKBACK_SIDE GetKnockbackSide(void) const { return knockbackSide_; }

	// 向きの取得
	const VECTOR& GetMoveDir(void) const { return moveDir_; }

	// 当たったら消える
	void OnHit(void);

private:

	// 座標
	VECTOR pos_;

	// 進む向き
	VECTOR moveDir_;

	// 進む距離
	float speed_;

	// 半径
	float radius_;

	// 当たったときのダメージ量
	int damage_;

	// 当たった側の反応
	HIT_REACTION reaction_;

	// 吹き飛ばす速さ
	float knockbackSpeed_;

	// 横に飛ばす割合
	float knockbackSideRate_;

	// 横に飛ばす向き
	KNOCKBACK_SIDE knockbackSide_;

	// 残りの寿命
	int lifeFrame_;

	// まだ飛んでいるか
	bool isAlive_;

	// 飛んでいる間のエフェクトの再生ハンドル
	int fireEffectHandle_;

	// 消す（爆発させるかどうかを選ぶ）
	void Die(bool isExplode);
};