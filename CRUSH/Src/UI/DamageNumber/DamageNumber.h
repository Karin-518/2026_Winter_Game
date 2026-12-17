#pragma once
#include <DxLib.h>

class DamageNumber
{
public:

	// コンストラクタ
	DamageNumber(const VECTOR& worldPos, int damage, float offsetX, bool isWoundHit);

	// デストラクタ
	~DamageNumber(void);

	// 更新
	void Update(void);

	// 描画
	void Draw(int fontHandle) const;

	// 表示し終わったか
	bool IsEnd(void) const;

private:

	// 出す位置(ワールド座標)。少しずつ上に動く
	VECTOR worldPos_;

	// ダメージの値
	int damage_;

	// 画面で左右にずらす量(数字が重ならないように)
	float offsetX_;

	// 出てからの経過フレーム
	int frame_;

	// 傷口に当たったか
	bool isWoundHit_;
};