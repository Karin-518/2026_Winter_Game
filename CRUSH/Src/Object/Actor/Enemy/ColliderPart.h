#pragma once
#include "../../Collider/Hurtbox.h"
#include "../../Common/Bone/BoneSegment.h"
#include "../../Common/Gauge/Gauge.h"
#include "BossPart.h"

class ActorBase;

class ColliderPart : public Hurtbox
{
public:

	// コンストラクタ
	ColliderPart(int modelId, const BossPartParam& param, ActorBase* owner);

	// デストラクタ
	~ColliderPart(void) override;

	// 更新
	void Update(void) override;

	// 部位を取得
	BOSS_PART GetPart(void) const { return part_; }

	// 傷口ゲージにダメージを溜める（傷口になったら、当たった位置を覚える）
	void AddWoundDamage(float damage, const VECTOR& hitPos);

	// 傷口かどうか
	bool IsWound(void) const { return isWound_; }

	// 傷口を閉じて、ゲージを 0 に戻す
	void CloseWound(void);

	// 傷口ゲージの取得（デバッグ表示用）
	const Gauge& GetWoundGauge(void) const { return woundGauge_; }

	// 傷口の位置（ワールド座標）
	VECTOR GetWoundPos(void) const;

	// 傷口の位置に球を描く（デバッグ表示用）
	void DrawWoundDebug(void) const;

private:

	// モデルのハンドル（傷口の位置をモデルの表面に合わせるのに使う）
	int modelId_;

	// 部位
	BOSS_PART part_;

	// 部位のカプセルの芯になるボーン
	BoneSegment boneSegment_;

	// 傷口になるまでのゲージ
	Gauge woundGauge_;

	// 傷口かどうか
	bool isWound_;

	// 今の攻撃が当たった位置（傷口になった瞬間に使う）
	VECTOR lastHitPos_;

	// 傷口の位置（始点のボーンから見た位置。ボスが動いてもついていく）
	VECTOR woundLocalPos_;

	// 当たった位置（カプセルの表面）から、モデルの表面の位置を求める
	VECTOR CalcModelSurfacePos(const VECTOR& hitPos) const;
};