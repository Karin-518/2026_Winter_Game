#include "PlayerHurtbox.h"

namespace
{
	// 半径
	constexpr float HURTBOX_RADIUS = 30.0f;

	// 頭のフレーム名
	constexpr const char* HEAD_FRAME_NAME = "mixamorig:Head";

	// 左足のフレーム名
	constexpr const char* LEFT_FOOT_FRAME_NAME = "mixamorig:LeftFoot";

	// 右足のフレーム名
	constexpr const char* RIGHT_FOOT_FRAME_NAME = "mixamorig:RightFoot";
}

PlayerHurtbox::PlayerHurtbox(int modelId, ActorBase* owner)
	:
	Hurtbox(ColliderBase::TAG::PLAYER, owner, HURTBOX_RADIUS),
	modelId_(modelId),
	headFrameIndex_(-1),
	leftFootFrameIndex_(-1),
	rightFootFrameIndex_(-1)
{
	headFrameIndex_ = MV1SearchFrame(modelId, HEAD_FRAME_NAME);
	leftFootFrameIndex_ = MV1SearchFrame(modelId, LEFT_FOOT_FRAME_NAME);
	rightFootFrameIndex_ = MV1SearchFrame(modelId, RIGHT_FOOT_FRAME_NAME);
}

PlayerHurtbox::~PlayerHurtbox(void)
{
}

void PlayerHurtbox::Update(void)
{
	// どれか一つが-1なら、何もしない
	if (headFrameIndex_ == -1 || leftFootFrameIndex_ == -1 || rightFootFrameIndex_ == -1) return;

	// 頭の位置
	VECTOR headPos = MV1GetFramePosition(modelId_, headFrameIndex_);
	
	// 左足の位置
	VECTOR leftFootPos = MV1GetFramePosition(modelId_, leftFootFrameIndex_);
	
	// 右足の位置
	VECTOR rightFootPos = MV1GetFramePosition(modelId_, rightFootFrameIndex_);

	// 両足の真ん中の位置
	VECTOR midFootPos = VScale(VAdd(leftFootPos, rightFootPos), 0.5f);

	SetSegment(midFootPos, headPos);
}