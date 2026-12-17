#include "../../Input/InputManager.h"
#include "../../Audio/AudioManager.h"
#include "../../Application.h"
#include "../../Common/Collision/Collision.h"
#include "../SceneManager.h"
#include "../TitleScene/TitleScene.h"

#include "GameOver.h"

GameOver::GameOver(void)
	:
	handle_(-1),
	alpha_(0.0f),
	isIncreasing_(false),
	pressKeyImg_(-1),
	pressPadImg_(-1)
{
}

GameOver::~GameOver(void)
{
}

void GameOver::Init(void)
{
	alpha_ = 255.0f;
	isIncreasing_ = false;
}

void GameOver::Load(void)
{
	AudioManager::GetInstance()->LoadSceneSound(LoadScene::GAMEOVER);
	pressKeyImg_ = LoadGraph("Data/Image/pressTitleKeyboard.png", false);
	pressPadImg_ = LoadGraph("Data/Image/pressTitlePad.png", false);
}

void GameOver::LoadEnd(void)
{
	Init();
	AudioManager::GetInstance()->PlayBGM(SOUND_ID::BGM_GAMEOVER);
}

void GameOver::Update(void)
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

void GameOver::Draw(void)
{
	DrawBox(0, 0, 1024, 640, 0x000000, true);
	DrawString(420, 200, "ゲームオーバー", 0xffffff);

	SetDrawBlendMode(DX_BLENDMODE_ALPHA, static_cast<int>(alpha_));
	int currentPress = pressPadImg_;

	if (InputManager::GetInstance()->GetActiveDevice() == InputManager::ActiveDevice::KEY_MOUSE)
	{
		currentPress = pressKeyImg_;
	}

	DrawRotaGraph(Application::SCREEN_SIZE_X / 2, Application::SCREEN_SIZE_Y / 2 + 200, 1.0, 0.0, currentPress, true);

	SetDrawBlendMode(DX_BLENDMODE_NOBLEND, 0);
}

void GameOver::Release(void)
{
	DeleteGraph(pressKeyImg_);
	DeleteGraph(pressPadImg_);

	AudioManager::GetInstance()->DeleteSceneSound(LoadScene::GAMEOVER);
}