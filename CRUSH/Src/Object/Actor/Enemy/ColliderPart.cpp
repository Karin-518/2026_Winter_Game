#include "ColliderPart.h"

ColliderPart::ColliderPart(int modelId, const BossPartParam& param, ActorBase* owner)
	:
	Hurtbox(ColliderBase::TAG::ENEMY, owner, param.radius_),
	part_(param.part_),
	boneSegment_(),
	woundGauge_(),
	isWound_(false)
{
	boneSegment_.Init(modelId, param.startFrameName_, param.endFrameName_);

	GaugeParam gaugeParam;
	gaugeParam.max = param.woundMax_;
	woundGauge_.Init(gaugeParam);

	// 満タンになったら傷口にする
	woundGauge_.SetOnFull([this]() { isWound_ = true; });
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

void ColliderPart::AddWoundDamage(float damage)
{
	// 傷口にならない部位、またはもう傷口なら溜めない
	if (woundGauge_.GetMax() <= 0.0f) return;
	if (isWound_) return;

	woundGauge_.Add(damage);
}

void ColliderPart::CloseWound(void)
{
	isWound_ = false;
	woundGauge_.Sub(woundGauge_.GetMax());
}