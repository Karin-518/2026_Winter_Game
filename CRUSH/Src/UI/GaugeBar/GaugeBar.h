#pragma once

// ゲージバーの設定
struct GaugeBarParam
{
	// 左上のX座標
	int posX = 0;

	// 左上のY座標
	int posY = 0;

	// バー全体の幅
	int width = 0;

	// バーの高さ
	int height = 0;

	// 枠の画像ハンドル
	int frameHandle = -1;

	// 中身の画像ハンドル
	int barHandle = -1;

	// 最初に表示する割合（0.0～1.0）
	float initRate = 1.0f;

	// 枠の画像の中で、中身を入れる範囲の左上X
	int barAreaX = 0;

	// 枠の画像の中で、中身を入れる範囲の左上Y
	int barAreaY = 0;

	// 枠の画像の中で、中身を入れる範囲の幅
	int barAreaWidth = 0;

	// 枠の画像の中で、中身を入れる範囲の高さ
	int barAreaHeight = 0;
};

class GaugeBar
{
public:

	// コンストラクタ
	GaugeBar(void);

	// デストラクタ
	~GaugeBar(void);

	// 初期化
	void Init(const GaugeBarParam& param);

	// 更新
	void Update(float targetRate);

	// 描画
	void Draw(void) const;

private:

	// 1フレームで、残りの差の何割を詰めるか
	static constexpr float LERP_RATE = 0.1f;

	// 差がこれより小さくなったら、本当の割合に合わせる
	static constexpr float SNAP_THRESHOLD = 0.001f;

	// 左上のX座標
	int posX_;

	// 左上のY座標
	int posY_;

	// バー全体の幅
	int width_;

	// バーの高さ
	int height_;

	// 中身を描く範囲の左上のX座標
	int barPosX_;

	// 中身を描く範囲の左上のY座標
	int barPosY_;

	// 中身を描く範囲の幅
	int barWidth_;

	// 中身を描く範囲の高さ
	int barHeight_;

	// 枠の画像ハンドル
	int frameHandle_;

	// 中身の画像ハンドル
	int barHandle_;

	// 中身の画像の元の幅
	int barImageWidth_;

	// 中身の画像の元の高さ
	int barImageHeight_;

	// 今表示している割合（0.0～1.0）
	float displayRate_;

	// 高さが0なら、枠の画像の縦横比から決める
	void CalcHeight(int frameImageWidth, int frameImageHeight);

	// 枠の大きさに合わせて、中身を描く範囲を決める
	void CalcBarArea(const GaugeBarParam& param, int frameImageWidth, int frameImageHeight);

	// 中身を描く
	void DrawBar(void) const;

	// 枠を描く
	void DrawFrame(void) const;
};