#pragma once
#include "../../Collider/Hurtbox.h"

class PlayerHurtbox : public Hurtbox
{
public:

	// コンストラクタ
	PlayerHurtbox(int modelId, ActorBase* owner);

	// デストラクタ
	~PlayerHurtbox(void) override;

	// 更新
	void Update(void) override;

private:

	// モデルID
	int modelId_;

	// 頭のフレーム
	int headFrameIndex_;

	// 左足のフレーム
	int leftFootFrameIndex_;

	// 右足のフレーム
	int rightFootFrameIndex_;
};