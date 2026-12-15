#pragma once
#include <DxLib.h>

class CameraShake
{
public:

	// コンストラクタ
	CameraShake(void);

	// デストラクタ
	~CameraShake(void);

	// 更新
	void Update(void);

	// カメラシェイクの開始
	void Start(float power, int frame);

	// 今のずれ
	VECTOR GetOffset(void) const { return offset_; }

private:

	// 残りのフレーム数
	int remainFrame_;

	// 揺らし始めた時のフレーム数
	int totalFrame_;

	// 今のずれ
	VECTOR offset_;

	// 揺れの強さ
	float power_;
};