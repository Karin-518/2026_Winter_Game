#include "../../../Resource/ResourceManager.h"
#include "../../../Common/Math/Math.h"

#include "SkyDome.h"

namespace
{
	// モデルの大きさ
	constexpr float SCALE = 50.0f;

	// モデルの回転
	constexpr float ANGLE = 0.01f;
}

SkyDome::SkyDome(void)
	:
	modelId_(-1),
	pos_({}),
	scales_({}),
	angles_({})
{
}

SkyDome::~SkyDome(void)
{
}

void SkyDome::Init(void)
{
	pos_ = Math::VECTOR_ZERO;
	MV1SetPosition(modelId_, pos_);

	scales_ = { SCALE, SCALE, SCALE };
	MV1SetScale(modelId_, scales_);

	angles_ = Math::VECTOR_ZERO;
	MV1SetRotationXYZ(modelId_, angles_);
}

void SkyDome::Load(void)
{
	// ステージモデルの読み込み
	modelId_ = ResourceManager::GetInstance()->Load(ResourceManager::SRC::SKYDOME).GetHandleId();
}

void SkyDome::LoadEnd(void)
{
	Init();
}

void SkyDome::Update(void)
{
	angles_.y += Math::Deg2Rad(ANGLE);
	MV1SetRotationXYZ(modelId_, angles_);
}

void SkyDome::Draw(void)
{
	// ステージモデル描画
	MV1DrawModel(modelId_);
}

void SkyDome::Release(void)
{
	modelId_ = -1;
}