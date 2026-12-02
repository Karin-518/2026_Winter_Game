#include <cmath>
#include <DxLib.h>
#include "../../Common/Math/Math.h"

#include "GaugeBar.h"

namespace
{
	// 1フレームで、残りの差の何割を詰めるか
	constexpr float LERP_RATE = 0.1f;

	// 差がこれより小さくなったら、本当の割合に合わせる
	constexpr float SNAP_THRESHOLD = 0.001f;

	// 中身の後ろの背景の色
	constexpr unsigned int BACK_COLOR = 0x000000;

	// 背景の濃さ（0～255）
	constexpr int BACK_ALPHA = 180;

	// 残りバーの明るさ（0～255。小さいほど暗い）
	constexpr int TRAIL_BRIGHT = 150;

	// 減ってから、残りバーが縮み始めるまでの待ちフレーム数
	constexpr int TRAIL_WAIT_FRAME = 30;
}

GaugeBar::GaugeBar(void)
	:
	posX_(0),
	posY_(0),
	width_(0),
	height_(0),
	barPosX_(0),
	barPosY_(0),
	barWidth_(0),
	barHeight_(0),
	frameHandle_(-1),
	barHandle_(-1),
	barImageWidth_(0),
	barImageHeight_(0),
	rate_(0.0f),
	trailRate_(0.0f),
	trailWaitFrame_(0),
	useTrail_(true)
{
}

GaugeBar::~GaugeBar(void)
{
}

void GaugeBar::Init(const GaugeBarParam& param)
{
	posX_ = param.posX;
	posY_ = param.posY;
	width_ = param.width;
	height_ = param.height;
	frameHandle_ = param.frameHandle;
	barHandle_ = param.barHandle;
	rate_ = param.initRate;
	trailRate_ = param.initRate;
	trailWaitFrame_ = 0;
	useTrail_ = param.useTrail;

	// 枠の画像の元の大きさ
	int frameImageWidth = 0;
	int frameImageHeight = 0;
	if (frameHandle_ != -1)
	{
		GetGraphSize(frameHandle_, &frameImageWidth, &frameImageHeight);
	}

	// 切り出して描くために、中身の画像の元の大きさを調べておく
	if (barHandle_ != -1)
	{
		GetGraphSize(barHandle_, &barImageWidth_, &barImageHeight_);
	}

	CalcHeight(frameImageWidth, frameImageHeight);
	CalcBarArea(param, frameImageWidth, frameImageHeight);
}

void GaugeBar::Update(float targetRate)
{
	// 残りバーを使わないなら、両方すぐ合わせて終わる
	if (!useTrail_)
	{
		rate_ = targetRate;
		trailRate_ = targetRate;
		return;
	}

	// 前のフレームより減っていたら、残りバーはしばらく待たせる
	if (targetRate < rate_)
	{
		trailWaitFrame_ = TRAIL_WAIT_FRAME;
	}

	// 中身は本当の割合にすぐ合わせる
	rate_ = targetRate;

	// 回復したときは、残りバーも一緒に合わせる
	if (trailRate_ < rate_)
	{
		trailRate_ = rate_;
		trailWaitFrame_ = 0;
		return;
	}

	UpdateTrail();
}

void GaugeBar::Draw(void) const
{
	DrawBack();
	DrawTrail();
	DrawBar();
	DrawFrame();
}

void GaugeBar::CalcHeight(int frameImageWidth, int frameImageHeight)
{
	// 高さが指定されていれば、そのまま使う
	if (height_ > 0) return;

	// 枠の画像がなければ、比率を計算できない
	if (frameImageWidth <= 0) return;

	// 幅 × (画像の高さ ÷ 画像の幅) で、縦横比を保った高さにする
	height_ = width_ * frameImageHeight / frameImageWidth;
}

void GaugeBar::CalcBarArea(const GaugeBarParam& param, int frameImageWidth, int frameImageHeight)
{
	// まずは枠全体を中身の範囲にしておく
	barPosX_ = posX_;
	barPosY_ = posY_;
	barWidth_ = width_;
	barHeight_ = height_;

	// 中身の範囲が指定されていない、または枠の画像がなければ、枠全体のまま
	if (param.barAreaWidth <= 0) return;
	if (frameImageWidth <= 0 || frameImageHeight <= 0) return;

	// 枠の画像を、何倍の大きさで描いているか
	float frameScaleX = static_cast<float>(width_) / static_cast<float>(frameImageWidth);
	float frameScaleY = static_cast<float>(height_) / static_cast<float>(frameImageHeight);

	// 画像の中の範囲を、同じ倍率で画面上の範囲にする
	barPosX_ = posX_ + static_cast<int>(param.barAreaX * frameScaleX);
	barPosY_ = posY_ + static_cast<int>(param.barAreaY * frameScaleY);
	barWidth_ = static_cast<int>(param.barAreaWidth * frameScaleX);
	barHeight_ = static_cast<int>(param.barAreaHeight * frameScaleY);
}

void GaugeBar::UpdateTrail(void)
{
	// 待ち時間中は縮まない
	if (trailWaitFrame_ > 0)
	{
		trailWaitFrame_--;
		return;
	}

	// 本当の割合との差
	float rateDifference = rate_ - trailRate_;

	// 差がとても小さければ、ぴったり合わせて終わる
	if (std::fabs(rateDifference) < SNAP_THRESHOLD)
	{
		trailRate_ = rate_;
		return;
	}

	// 残りの差の LERP_RATE 割だけ近づける
	trailRate_ = Math::Lerp(trailRate_, rate_, LERP_RATE);
}

int GaugeBar::CalcRateWidth(float rate) const
{
	return static_cast<int>(barWidth_ * rate);
}

void GaugeBar::DrawBack(void) const
{
	// 背景は割合に関係なく、中身の範囲全体に描く
	SetDrawBlendMode(DX_BLENDMODE_ALPHA, BACK_ALPHA);
	DrawBox(barPosX_, barPosY_, barPosX_ + barWidth_, barPosY_ + barHeight_, BACK_COLOR, true);

	// ほかの描画まで半透明にならないように戻す
	SetDrawBlendMode(DX_BLENDMODE_NOBLEND, 0);
}

void GaugeBar::DrawTrail(void) const
{
	// 中身と同じか短ければ、中身に隠れて見えないので描かない
	if (trailRate_ <= rate_) return;

	// 同じ画像を暗くして描く
	SetDrawBright(TRAIL_BRIGHT, TRAIL_BRIGHT, TRAIL_BRIGHT);
	DrawBarImage(trailRate_);

	// ほかの描画まで暗くならないように戻す
	SetDrawBright(255, 255, 255);
}

void GaugeBar::DrawBar(void) const
{
	DrawBarImage(rate_);
}

void GaugeBar::DrawBarImage(float rate) const
{
	// 画像がない、または空なら描かない
	if (barHandle_ == -1) return;
	if (rate <= 0.0f) return;

	// 画面に描く幅
	int drawWidth = CalcRateWidth(rate);

	// 画像から切り出す幅
	int cutWidth = static_cast<int>(barImageWidth_ * rate);

	DrawRectExtendGraph(
		barPosX_, barPosY_, barPosX_ + drawWidth, barPosY_ + barHeight_,
		0, 0, cutWidth, barImageHeight_,
		barHandle_, true);
}

void GaugeBar::DrawFrame(void) const
{
	// 画像がなければ描かない
	if (frameHandle_ == -1) return;

	DrawExtendGraph(posX_, posY_, posX_ + width_, posY_ + height_, frameHandle_, true);
}