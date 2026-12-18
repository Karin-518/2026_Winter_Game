#include <cmath>
#include <DxLib.h>

#include "Loading.h"

namespace
{
	// 点の数
	constexpr int DOT_NUM = 3;

	// 一つ目の点の位置
	constexpr float DOT_START_X = 925.0f;
	constexpr float DOT_BASE_Y = 605.0f;

	// 点と点の間隔
	constexpr float DOT_SPACING = 12.0f;

	// ジャンプの高さ
	constexpr float JUMP_HEIGHT = 8.0f;

	// 一回の動きにかかる時間
	constexpr int JUMP_CYCLE_MS = 900;

	// 一回の動きのうち、跳ねている時間の割合
	constexpr float JUMP_TIME_RATE = 0.4f;

	// 点ごとに遅らせる割合
	constexpr float DOT_DELAY_RATE = 0.15f;
}

// コンストラクタ
Loading::Loading(void)
	: 
	handle_(-1),
	posX_(0),
	posY_(0),
	isLoading_(false),
	loadTimer_(0),
	dotHandle_(-1),
	startTime_(0)
{}

// デストラクタ
Loading::~Loading(void)
{}

// 初期化
void Loading::Init(void)
{
	loadTimer_ = 0;
	isLoading_ = false;
	posX_ = 0.0f;
	posY_ = 0.0f;
}

// 読み込み
void Loading::Load(void)
{
	handle_ = LoadGraph("Data/Image/Loading/Loading.png");
	dotHandle_ = LoadGraph("Data/Image/Loading/loadingCircle.png");
}

// 更新
void Loading::Update(void)
{
	loadTimer_++;

	// 読込中のものがなくなったら or 最低ロード時間経過
	if (GetASyncLoadNum() == 0 && loadTimer_ >= MIN_LOAD_TIME)
	{
		// ロード終了
		Init();
	}
	// 読み込み中
	else
	{
		// ロード画面を動作させるならここに記述
	}
}

// 描画
void Loading::Draw(void)
{
	DrawGraphF(
		posX_, posY_,	// 座標
		handle_,		// ハンドル
		true			// 透過フラグ
	);

	// ロードが始まってからの時間(ミリ秒)
	int elapsedTime = GetNowCount() - startTime_;

	// 今が1回の動きのどこか(0.0～1.0)
	float cycleRate = static_cast<float>(elapsedTime % JUMP_CYCLE_MS) / JUMP_CYCLE_MS;

	for (int dotIndex = 0; dotIndex < DOT_NUM; dotIndex++)
	{
		// この点の動きの進み具合(後ろの点ほど遅らせる)
		float dotRate = cycleRate - DOT_DELAY_RATE * dotIndex;

		// マイナスになったら1周前に戻す(0.0～1.0に収める)
		if (dotRate < 0.0f)
		{
			dotRate += 1.0f;
		}

		// 跳ねている時間だけ上に上げる(それ以外は地面で待つ)
		float jumpOffset = 0.0f;
		if (dotRate < JUMP_TIME_RATE)
		{
			// 跳ねている時間の中での進み具合(0.0～1.0)
			float jumpProgress = dotRate / JUMP_TIME_RATE;
			jumpOffset = sinf(jumpProgress * DX_PI_F) * JUMP_HEIGHT;
		}

		// この点の位置
		float dotX = DOT_START_X + DOT_SPACING * dotIndex;
		float dotY = DOT_BASE_Y - jumpOffset;

		DrawGraphF(dotX, dotY, dotHandle_, true);
	}
}

// 解放
void Loading::Release(void)
{
	DeleteGraph(handle_);
	DeleteGraph(dotHandle_);
}

// 非同期読み込みに切り替える
void Loading::StartAsyncLoad(void)
{
	isLoading_ = true;
	startTime_ = GetNowCount();
	// 非同期読み込み開始
	SetUseASyncLoadFlag(true);
}

// 同期読み込みに切り替える
void Loading::EndAsyncLoad(void)
{
	// 非同期読み込み終了
	SetUseASyncLoadFlag(false);
}