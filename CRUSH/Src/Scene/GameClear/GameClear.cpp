#include "../../Input/InputManager.h"
#include "../../Audio/AudioManager.h"
#include "../../Application.h"
#include "../../Common/Collision/Collision.h"
#include "../SceneManager.h"
#include "../TitleScene/TitleScene.h"

#include "GameClear.h"

GameClear::GameClear(void)
	:
	handle_(-1),
	alpha_(0.0f),
	isIncreasing_(false),
	pressKeyImg_(-1),
	pressPadImg_(-1),
	gameClearImg_(-1)
{
}

GameClear::~GameClear(void)
{
}

void GameClear::Init(void)
{
	alpha_ = 255.0f;
	isIncreasing_ = false;
}

void GameClear::Load(void)
{
	AudioManager::GetInstance()->LoadSceneSound(LoadScene::GAMECLEAR);
	pressKeyImg_ = LoadGraph("Data/Image/pressTitleKeyboard.png");
	pressPadImg_ = LoadGraph("Data/Image/pressTitlePad.png");
	gameClearImg_ = LoadGraph("Data/Image/GameClear/GameClear.png");
}

void GameClear::LoadEnd(void)
{
	Init();
	AudioManager::GetInstance()->PlayBGM(SOUND_ID::BGM_GAMECLEAR);
}

void GameClear::Update(void)
{
	if (InputManager::GetInstance()->IsActionUp(INPUT_INFO::ACTION::DECIDE))
	{
		// タイトルへ
		SceneManager::GetInstance()->JumpScene(std::make_shared<TitleScene>());
		return;
	}

	// ボタンのアルファ値を変化させる
	if (isIncreasing_)
	{
		alpha_ += 5.0f;

		// 増加が最大になったら減少に切り替える
		if (alpha_ >= 255.0f)
		{
			alpha_ = 255.0f;
			isIncreasing_ = false;
		}
	}
	else
	{
		alpha_ -= 5.0f; // 減少速度

		// 減少が最小になったら増加に切り替える
		if (alpha_ <= 0.0f)
		{
			alpha_ = 0.0f;
			isIncreasing_ = true;
		}
	}
}

void GameClear::Draw(void)
{
	DrawGraph(0, 0, gameClearImg_, true);
	//SetDrawBlendMode(DX_BLENDMODE_ALPHA, 50);
	//DrawBox(0, 0, Application::SCREEN_SIZE_X, Application::SCREEN_SIZE_Y, 0x000000, true);
	//SetDrawBlendMode(DX_BLENDMODE_NOBLEND, 0);


	SetDrawBlendMode(DX_BLENDMODE_ALPHA, static_cast<int>(alpha_));

	int currentPress = pressPadImg_;

	if (InputManager::GetInstance()->GetActiveDevice() == InputManager::ActiveDevice::KEY_MOUSE)
	{
		currentPress = pressKeyImg_;
	}

	DrawRotaGraph(Application::SCREEN_SIZE_X / 2, Application::SCREEN_SIZE_Y / 2 + 200, 1.0, 0.0, currentPress, true);

	SetDrawBlendMode(DX_BLENDMODE_NOBLEND, 0);
}

void GameClear::Release(void)
{
	DeleteGraph(pressKeyImg_);
	DeleteGraph(pressPadImg_);
	DeleteGraph(gameClearImg_);

	AudioManager::GetInstance()->DeleteSceneSound(LoadScene::GAMECLEAR);
}