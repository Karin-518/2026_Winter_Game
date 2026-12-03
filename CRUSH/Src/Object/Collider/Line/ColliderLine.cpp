#include "../Model/ColliderModel.h"

#include "ColliderLine.h"

ColliderLine::ColliderLine(TAG tag, const VECTOR* followPos, const VECTOR& localStart, const VECTOR& localEnd)
	:
	ColliderBase(SHAPE::LINE, tag, followPos),
	localStart_(localStart),
	localEnd_(localEnd)
{
}

ColliderLine::~ColliderLine(void)
{
}

void ColliderLine::Draw(void) const
{
	DrawLine3D(GetPosStart(), GetPosEnd(), DEBUG_COLOR);
}

VECTOR ColliderLine::GetPosStart(void) const
{
	return GetRotPos(localStart_);
}

VECTOR ColliderLine::GetPosEnd(void) const
{
	return GetRotPos(localEnd_);
}

bool ColliderLine::SnapToGround(const ColliderModel& model, VECTOR& pos) const
{
	const MV1_COLL_RESULT_POLY hit = model.GetNearestHitPolyLine(GetPosStart(), GetPosEnd());

	// 地面がない
	if (!hit.HitFlag) return false;

	// 足元の高さを地面に合わせる
	pos.y = hit.HitPosition.y;
	return true;
}