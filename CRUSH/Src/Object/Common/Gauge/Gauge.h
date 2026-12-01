#pragma once
#include <DxLib.h>

class Gauge
{
public:

	// コンストラクタ
	Gauge(void);

	// デストラクタ
	virtual ~Gauge(void);

	// 初期化
	virtual void Init(void);

	// 読み込み
	virtual void Load(void);

	// 読み込み後
	virtual void LoadEnd(void);

	// 更新
	void Update(int current, int max);

	// 描画
	virtual void Draw(void);

	// 解放
	virtual void Release(void);

protected:

	// ゲージの中の描画用ハンドル
	int handle_;

	// ゲージの枠組みの描画用ハンドル
	int frameHandle_;

	// 左上のX座標
	int posX_;

	// 左上のY座標
	int posY_;

	// バー全体の幅
	int width_;

	// バーの高さ
	int height_;

	// 残りHPの割合（0.0～1.0）
	float rate_;
};