#pragma once
#include "PixelMaterial.h"
#include "PixelRenderer.h"

class PostProcess
{
public:

	// コンストラクタ
	PostProcess(void);

	// デストラクタ
	~PostProcess(void);

	// 更新
	void Update(void);

	// 描画
	void Draw(int srcScreen);

	// ビネットの強さを設定する
	void SetVignettePower(float power) { targetVignettePower_ = power; }

private:

	// 定数バッファの何番目に何を入れるか
	enum class PARAM_INDEX
	{
		VIGNETTE,
		MAX
	};

	// 元の画面を入れるテクスチャの番号
	static constexpr int SRC_TEXTURE_INDEX = 0;

	// 目標値に近づく速さ
	static constexpr float LERP_SPEED = 0.05f;

	// 目標値に着いたとみなす差
	static constexpr float ARRIVE_DISTANCE = 0.0001f;

	// シェーダーと定数バッファ
	PixelMaterial material_;

	// 画面全体の四角形を描く
	PixelRenderer renderer_;

	// ビネットの強さ
	float targetVignettePower_;

	// ビネットの強さ
	float currentVignettePower_;

	// 今の値を目標値に少し近づける
	void Approach(float& current, float target);

	// 今の値を定数バッファに入れる
	void ApplyParams(void);
};