#include "ColliderPart.h"

namespace
{
	// 傷口のデバッグ表示の球の半径
	constexpr float WOUND_DEBUG_RADIUS = 15.0f;

	// 傷口のデバッグ表示の色
	constexpr unsigned int WOUND_DEBUG_COLOR = 0xff2020;

	// モデルの表面を探す線の始点を、カプセルの半径の何倍外から始めるか
	// （カプセルよりモデルが太い所でも、外側から当てられるように）
	constexpr float SURFACE_RAY_START_RATE = 2.0f;
}

ColliderPart::ColliderPart(int modelId, const BossPartParam& param, ActorBase* owner)
	:
	Hurtbox(ColliderBase::TAG::ENEMY, owner, param.radius_),
	modelId_(modelId),
	part_(param.part_),
	boneSegment_(),
	woundGauge_(),
	isWound_(false),
	lastHitPos_({}),
	woundLocalPos_({})
{
	boneSegment_.Init(modelId, param.startFrameName_, param.endFrameName_);

	GaugeParam gaugeParam;
	gaugeParam.max = param.woundMax_;
	woundGauge_.Init(gaugeParam);

	// 満タンになったら傷口にして、当たった位置をボーンから見た位置で覚える
	woundGauge_.SetOnFull([this]()
	{
		isWound_ = true;
		VECTOR woundPos = CalcModelSurfacePos(lastHitPos_);
		woundLocalPos_ = VTransform(woundPos, MInverse(boneSegment_.GetStartMatrix()));
	});
}

ColliderPart::~ColliderPart(void)
{
}

void ColliderPart::Update(void)
{
	boneSegment_.Update();

	// フレームが見つかっていない
	if (!boneSegment_.IsValid()) return;

	SetSegment(boneSegment_.GetStartPos(), boneSegment_.GetEndPos());
}

void ColliderPart::AddWoundDamage(float damage, const VECTOR& hitPos)
{
	// 傷口にならない部位、またはもう傷口なら溜めない
	if (woundGauge_.GetMax() <= 0.0f) return;
	if (isWound_) return;

	// 満タンになったときに使うので、先に覚えておく
	lastHitPos_ = hitPos;

	woundGauge_.Add(damage);
}

void ColliderPart::CloseWound(void)
{
	isWound_ = false;
	woundGauge_.Sub(woundGauge_.GetMax());
}

VECTOR ColliderPart::CalcModelSurfacePos(const VECTOR& hitPos) const
{
	// カプセルの芯の上で、当たった位置に一番近い点
	VECTOR corePos = GetClosestPos(hitPos);

	// 芯から当たった位置への向き（同じ位置なら探せないので、そのまま返す）
	VECTOR toHit = VSub(hitPos, corePos);
	if (VSize(toHit) <= 0.0f) return hitPos;
	VECTOR dir = VNorm(toHit);

	// 外側から芯へ向かう線で、モデルの表面を探す
	VECTOR rayStart = VAdd(corePos, VScale(dir, GetRadius() * SURFACE_RAY_START_RATE));

	// 今のアニメの形で調べる
	MV1RefreshCollInfo(modelId_, -1);
	MV1_COLL_RESULT_POLY hit = MV1CollCheck_Line(modelId_, -1, rayStart, corePos);

	// 見つからなければ、カプセルの表面のまま
	if (hit.HitFlag == 0) return hitPos;

	return hit.HitPosition;
}

VECTOR ColliderPart::GetWoundPos(void) const
{
	return VTransform(woundLocalPos_, boneSegment_.GetStartMatrix());
}

void ColliderPart::DrawWoundDebug(void) const
{
	// 傷口の部位だけ描く（怯んで傷口が閉じたら消える）
	if (!isWound_) return;

	DrawSphere3D(GetWoundPos(), WOUND_DEBUG_RADIUS, 8, WOUND_DEBUG_COLOR, WOUND_DEBUG_COLOR, true);
}
