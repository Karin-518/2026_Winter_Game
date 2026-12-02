#include <cmath>
#include <DxLib.h>
#include "../../Common/Math/Math.h"

#include "GaugeBar.h"

namespace
{
	// ’†g‚ÌŒã‚ë‚Ì”wŒi‚ÌF
	static constexpr unsigned int BACK_COLOR = 0x000000;

	// ”wŒi‚Ì”Z‚³i0`255j
	static constexpr int BACK_ALPHA = 180;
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
	displayRate_(0.0f)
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
	displayRate_ = param.initRate;

	// ˜g‚Ì‰æ‘œ‚ÌŒ³‚Ì‘å‚«‚³
	int frameImageWidth = 0;
	int frameImageHeight = 0;
	if (frameHandle_ != -1)
	{
		GetGraphSize(frameHandle_, &frameImageWidth, &frameImageHeight);
	}

	// Ø‚èo‚µ‚Ä•`‚­‚½‚ß‚ÉA’†g‚Ì‰æ‘œ‚ÌŒ³‚Ì‘å‚«‚³‚ğ’²‚×‚Ä‚¨‚­
	if (barHandle_ != -1)
	{
		GetGraphSize(barHandle_, &barImageWidth_, &barImageHeight_);
	}

	CalcHeight(frameImageWidth, frameImageHeight);
	CalcBarArea(param, frameImageWidth, frameImageHeight);
}

void GaugeBar::Update(float targetRate)
{
	// –{“–‚ÌŠ„‡‚Æ‚Ì·
	float rateDifference = targetRate - displayRate_;

	// ·‚ª‚Æ‚Ä‚à¬‚³‚¯‚ê‚ÎA‚Ò‚Á‚½‚è‡‚í‚¹‚ÄI‚í‚é
	if (std::fabs(rateDifference) < SNAP_THRESHOLD)
	{
		displayRate_ = targetRate;
		return;
	}

	// c‚è‚Ì·‚Ì LERP_RATE Š„‚¾‚¯‹ß‚Ã‚¯‚é
	displayRate_ = Math::Lerp(displayRate_, targetRate, LERP_RATE);
}

void GaugeBar::Draw(void) const
{
	// ”wŒi
	SetDrawBlendMode(DX_BLENDMODE_ALPHA, BACK_ALPHA);
	DrawBox(barPosX_, barPosY_, barPosX_ + barWidth_, barPosY_ + barHeight_, BACK_COLOR, true);
	SetDrawBlendMode(DX_BLENDMODE_NOBLEND, 0);

	DrawBar();
	DrawFrame();
}

void GaugeBar::CalcHeight(int frameImageWidth, int frameImageHeight)
{
	// ‚‚³‚ªw’è‚³‚ê‚Ä‚¢‚ê‚ÎA‚»‚Ì‚Ü‚Üg‚¤
	if (height_ > 0) return;

	// ˜g‚Ì‰æ‘œ‚ª‚È‚¯‚ê‚ÎA”ä—¦‚ğŒvZ‚Å‚«‚È‚¢
	if (frameImageWidth <= 0) return;

	// • ~ (‰æ‘œ‚Ì‚‚³ € ‰æ‘œ‚Ì•) ‚ÅAc‰¡”ä‚ğ•Û‚Á‚½‚‚³‚É‚·‚é
	height_ = width_ * frameImageHeight / frameImageWidth;
}

void GaugeBar::CalcBarArea(const GaugeBarParam& param, int frameImageWidth, int frameImageHeight)
{
	// ‚Ü‚¸‚Í˜g‘S‘Ì‚ğ’†g‚Ì”ÍˆÍ‚É‚µ‚Ä‚¨‚­
	barPosX_ = posX_;
	barPosY_ = posY_;
	barWidth_ = width_;
	barHeight_ = height_;

	// ’†g‚Ì”ÍˆÍ‚ªw’è‚³‚ê‚Ä‚¢‚È‚¢A‚Ü‚½‚Í˜g‚Ì‰æ‘œ‚ª‚È‚¯‚ê‚ÎA˜g‘S‘Ì‚Ì‚Ü‚Ü
	if (param.barAreaWidth <= 0) return;
	if (frameImageWidth <= 0 || frameImageHeight <= 0) return;

	// ˜g‚Ì‰æ‘œ‚ğA‰½”{‚Ì‘å‚«‚³‚Å•`‚¢‚Ä‚¢‚é‚©
	float frameScaleX = static_cast<float>(width_) / static_cast<float>(frameImageWidth);
	float frameScaleY = static_cast<float>(height_) / static_cast<float>(frameImageHeight);

	// ‰æ‘œ‚Ì’†‚Ì”ÍˆÍ‚ğA“¯‚¶”{—¦‚Å‰æ–Êã‚Ì”ÍˆÍ‚É‚·‚é
	barPosX_ = posX_ + static_cast<int>(param.barAreaX * frameScaleX);
	barPosY_ = posY_ + static_cast<int>(param.barAreaY * frameScaleY);
	barWidth_ = static_cast<int>(param.barAreaWidth * frameScaleX);
	barHeight_ = static_cast<int>(param.barAreaHeight * frameScaleY);
}

void GaugeBar::DrawBar(void) const
{
	// ‰æ‘œ‚ª‚È‚¢A‚Ü‚½‚Í‹ó‚È‚ç•`‚©‚È‚¢
	if (barHandle_ == -1) return;
	if (displayRate_ <= 0.0f) return;

	// ‰æ–Ê‚É•`‚­•
	int drawWidth = static_cast<int>(barWidth_ * displayRate_);

	// ‰æ‘œ‚©‚çØ‚èo‚·•i‰æ‘œ‚Ì¶‚©‚çAŠ„‡‚Ì•ª‚¾‚¯j
	int cutWidth = static_cast<int>(barImageWidth_ * displayRate_);

	DrawRectExtendGraph(
		barPosX_, barPosY_, barPosX_ + drawWidth, barPosY_ + barHeight_,
		0, 0, cutWidth, barImageHeight_,
		barHandle_, true);
}

void GaugeBar::DrawFrame(void) const
{
	// ‰æ‘œ‚ª‚È‚¯‚ê‚Î•`‚©‚È‚¢
	if (frameHandle_ == -1) return;

	DrawExtendGraph(posX_, posY_, posX_ + width_, posY_ + height_, frameHandle_, true);
}