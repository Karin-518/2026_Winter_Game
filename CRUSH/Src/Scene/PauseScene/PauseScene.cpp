#include "../../Application.h"
#include "../../Audio/AudioManager.h"
#include "../../Input/InputManager.h"
#include "../../Common/Collision/Collision.h"
#include "../SceneManager.h"
#include "../GameScene/GameScene.h"
#include "../Confirm/ConfirmScene.h"

#include "PauseScene.h"

namespace
{
	// 選択肢の画像サイズ
	constexpr int SELECT_SIZE_X = 240;
	constexpr int SELECT_SIZE_Y = 36;

	//CONTINUE
	constexpr RECT CONTINUE_RECT = { 90, 160, 90 + SELECT_SIZE_X,  160 + SELECT_SIZE_Y };

	// EXIT
	constexpr RECT EXIT_RECT = { 90, 210, 90 + SELECT_SIZE_X,  210 + SELECT_SIZE_Y };

	// 初期選択
	constexpr int DEFAULT_SELECT_INDEX = 0;

	// 何も選択していないときの添え字
	constexpr int NO_SELECT_INDEX = -1;

	// 無効なハンドル
	constexpr int INVALID_HANDLE = -1;

	// ポーズ画面の背景色の濃さ
	constexpr int BACKGROUND_ALPHA = 80;
}

PauseScene::PauseScene(void)
	:
	selectIndex_(DEFAULT_SELECT_INDEX),
	menuButtons_{},
	backGround_(-1),
	continueImg_(-1),
	quitImg_(-1),
	frameImg_(-1)
{
}

PauseScene::~PauseScene(void)
{
}

void PauseScene::Init(void)
{
	selectIndex_ = NO_SELECT_INDEX;

	// ポーズ中はマウスカーソルを動かせるようにする
	InputManager::GetInstance()->SetMouseLock(false);
}

void PauseScene::Load(void)
{
	// 二重に読み込まれてもボタンが増えないようにする
	menuButtons_.clear();
	
	continueImg_ = LoadGraph("Data/Image/Pause/continue.png");
	quitImg_ = LoadGraph("Data/Image/Pause/quit.png");

	// ボタンの追加
	AddButton(MENU_TYPE::CONTINUE, continueImg_, CONTINUE_RECT);
	AddButton(MENU_TYPE::EXIT, quitImg_, EXIT_RECT);

	backGround_ = LoadGraph("Data/Image/Pause/pauseBackGround.png");
	frameImg_ = LoadGraph("Data/Image/Pause/pauseSelectFrame.png");
}

void PauseScene::LoadEnd(void)
{
	Init();
}

void PauseScene::Update(void)
{
	// ポーズ中にポーズボタンを押したら
	if (InputManager::GetInstance()->IsActionUp(INPUT_INFO::ACTION::PAUSE))
	{
		AudioManager::GetInstance()->PlaySE(SOUND_ID::SYS_BUTTON_CANCEL);
		// ゲームシーンへ
		Execute(MENU_TYPE::CONTINUE);
		return;
	}

	// 選択処理
	UpdateSelect();

	// 選択した項目を実行
	Decide();
}

void PauseScene::Draw(void)
{
	// 背景
	SetDrawBlendMode(DX_BLENDMODE_ALPHA, BACKGROUND_ALPHA);
	DrawBox(0, 0, Application::SCREEN_SIZE_X, Application::SCREEN_SIZE_Y, 0x000000, true);
	SetDrawBlendMode(DX_BLENDMODE_NOBLEND, 0);

	DrawGraph(20, 60, backGround_, true);

	if (menuButtons_.empty()) return;

	// 選択中の項目に枠を描く(文字より先に描いて、文字が上に来るようにする)
	if (selectIndex_ != NO_SELECT_INDEX)
	{
		const RECT& selectRect = menuButtons_[selectIndex_].rect_;
		DrawGraph(selectRect.left - 20, selectRect.top, frameImg_, true);
	}

	// 項目の描画
	for (const auto& button : menuButtons_)
	{
		DrawGraph(button.rect_.left, button.rect_.top,
			button.graphHandle_, true);
	}
}

void PauseScene::Release(void)
{
	menuButtons_.clear();

	DeleteGraph(backGround_);
	DeleteGraph(continueImg_);
	DeleteGraph(quitImg_);
	DeleteGraph(frameImg_);
}

void PauseScene::AddButton(MENU_TYPE type, int handle, const RECT& rect)
{
	menuButtons_.push_back({ type, handle, rect });
}

void PauseScene::UpdateSelect(void)
{
	// キーボード・パッド
	SelectByAction();

	// マウス
	SelectByMouse();
}

void PauseScene::SelectByAction(void)
{
	if (menuButtons_.empty()) return;

	bool isUpPressed = InputManager::GetInstance()->IsActionDown(INPUT_INFO::ACTION::UI_MOVE_UP);
	bool isDownPressed = InputManager::GetInstance()->IsActionDown(INPUT_INFO::ACTION::UI_MOVE_DOWN);

	// 未選択のときは、キーを押したら初期位置を選ぶだけにする
	if (selectIndex_ == NO_SELECT_INDEX)
	{
		if (!isUpPressed && !isDownPressed) return;

		AudioManager::GetInstance()->PlaySE(SOUND_ID::SYS_SELECT);
		selectIndex_ = DEFAULT_SELECT_INDEX;
		return;
	}

	int buttonCount = static_cast<int>(menuButtons_.size());

	// 下へ
	if (isDownPressed && selectIndex_ < buttonCount - 1)
	{
		AudioManager::GetInstance()->PlaySE(SOUND_ID::SYS_SELECT);
		selectIndex_++;
	}

	// 上へ
	if (isUpPressed && selectIndex_ > 0)
	{
		AudioManager::GetInstance()->PlaySE(SOUND_ID::SYS_SELECT);
		selectIndex_--;
	}
}

void PauseScene::SelectByMouse(void)
{
	// マウスを動かしていないときは、パッドの選択を上書きしない
	if (!IsMouseMoved()) return;

	int mouseX, mouseY;
	GetMousePoint(&mouseX, &mouseY);

	// マウスが乗っているボタンの添字（どこにも乗っていなければ NO_SELECT_INDEX）
	int hoveredIndex = FindHoveredButtonIndex(mouseX, mouseY);

	// 別のボタンに乗ったときだけ音を鳴らす（外に出たときは鳴らさない）
	if (hoveredIndex != selectIndex_ && hoveredIndex != NO_SELECT_INDEX)
	{
		AudioManager::GetInstance()->PlaySE(SOUND_ID::SYS_SELECT);
	}

	selectIndex_ = hoveredIndex;
}

void PauseScene::Decide(void)
{
	if (menuButtons_.empty()) return;

	if (selectIndex_ == NO_SELECT_INDEX) return;

	if (!IsDecidedByAction() && !IsDecidedByMouse()) return;

	AudioManager::GetInstance()->PlaySE(SOUND_ID::SYS_BUTTON_DECIDE);
	Execute(menuButtons_[selectIndex_].menuType_);
}

bool PauseScene::IsDecidedByAction(void)
{
	return InputManager::GetInstance()->IsActionUp(INPUT_INFO::ACTION::DECIDE);
}

bool PauseScene::IsDecidedByMouse(void)
{
	if (!InputManager::GetInstance()->IsActionUp(INPUT_INFO::ACTION::DECIDE)) return false;

	if (selectIndex_ == NO_SELECT_INDEX) return false;

	int mouseX, mouseY;
	GetMousePoint(&mouseX, &mouseY);

	// 選択中のボタンの上でクリックしたときだけ決定
	return Collision2D::HitPointRect(mouseX, mouseY, menuButtons_[selectIndex_].rect_);
}

void PauseScene::Execute(MENU_TYPE type)
{
	switch (type)
	{
	case MENU_TYPE::CONTINUE:
		InputManager::GetInstance()->SetMouseLock(true);
		SceneManager::GetInstance()->PopScene();
		break;

	case MENU_TYPE::EXIT:
		SceneManager::GetInstance()->PushScene(std::make_shared<ConfirmScene>());
		break;

	default:
		break;
	}
}

bool PauseScene::IsMouseMoved(void)
{
	auto move = InputManager::GetInstance()->GetMouseMove();

	if (move.x != 0.0f) return true;
	if (move.y != 0.0f) return true;

	return false;
}

int PauseScene::FindHoveredButtonIndex(int mouseX, int mouseY) const
{
	int buttonCount = static_cast<int>(menuButtons_.size());

	for (int buttonIndex = 0; buttonIndex < buttonCount; buttonIndex++)
	{
		if (Collision2D::HitPointRect(mouseX, mouseY, menuButtons_[buttonIndex].rect_)) return buttonIndex;
	}

	return NO_SELECT_INDEX;
}