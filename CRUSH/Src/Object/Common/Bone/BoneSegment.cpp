#include "BoneSegment.h"

BoneSegment::BoneSegment(void)
	:
	modelId_(-1),
	startFrameIndex_(-1),
	endFrameIndex_(-1),
	startPos_({}),
	endPos_({})
{
}

BoneSegment::~BoneSegment(void)
{
}

bool BoneSegment::Init(int modelId, const TCHAR* startFrameName, const TCHAR* endFrameName)
{
	modelId_ = modelId;
	startFrameIndex_ = MV1SearchFrame(modelId, startFrameName);
	endFrameIndex_ = MV1SearchFrame(modelId, endFrameName);

	// 見つからなければ名前の間違いを知らせる
	if (!IsValid())
	{
		printfDx("ボーンが見つかりません：%s / %s\n", startFrameName, endFrameName);
	}

	return IsValid();
}

void BoneSegment::Update(void)
{
	// フレームが見つかっていなければ何もしない
	if (!IsValid()) return;

	startPos_ = MV1GetFramePosition(modelId_, startFrameIndex_);
	endPos_ = MV1GetFramePosition(modelId_, endFrameIndex_);
}

MATRIX BoneSegment::GetStartMatrix(void) const
{
	// フレームが見つかっていなければ、何も変えない行列
	if (!IsValid()) return MGetIdent();

	return MV1GetFrameLocalWorldMatrix(modelId_, startFrameIndex_);
}

bool BoneSegment::IsValid(void) const
{
	// フレームが見つからないならfalseを返す
	if (startFrameIndex_ == -1) return false;
	if (endFrameIndex_ == -1) return false;

	return true;
}
