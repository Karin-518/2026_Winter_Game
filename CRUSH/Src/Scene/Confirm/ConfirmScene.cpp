#include <DxLib.h>

#include "../../Application.h"
#include "../../Audio/AudioManager.h"
#include "../../Input/InputManager.h"
#include "../../Common/Collision/Collision.h"
#include "../SceneManager.h"

#include "ConfirmScene.h"

namespace
{
	// 確認画面の画像（未選択・「はい」選択中・「いいえ」選択中の3コマが横に並んでいる）
	constexpr const char* CONFIRM_IMAGE_PATH = "Data/Image/Confirm/exitConfirm.png";

	// 画像の横・縦のコマ数
	constexpr int IMAGE_COUNT_X = 3;
	constexpr int IMAGE_COUNT_Y = 1;

	// 1コマの大きさ（画面サイズと同じ）
	constexpr int IMAGE_WIDTH = 1024;
	constexpr int IMAGE_HEIGHT = 640;

	// はい（画像の選択枠の位置に合わせる）
	constexpr RECT YES_RECT = { 306, 368, 462, 433 };

	// いいえ（画像の選択枠の位置に合わせる）
	constexpr RECT NO_RECT = { 562, 368, 718, 433 };

	// 初期選択
	constexpr int DEFAULT_SELECT_INDEX = 1;

	// 何も選択していないときの添え字
	constexpr int NO_SELECT_INDEX = -1;

	// 無効なハンドル
	constexpr int INVALID_HANDLE = -1;
}

ConfirmScene::ConfirmScene(void)
	:
	selectIndex_(DEFAULT_SELECT_INDEX),
	menuButtons_{},
	imageHandles_{}
{
	imageHandles_.fill(INVALID_HANDLE);
}

ConfirmScene::~ConfirmScene(void)
{
}

void ConfirmScene::Init(void)
{
	selectIndex_ = DEFAULT_SELECT_INDEX;

	// 確認中はマウスカーソルを動かせるようにする
	InputManager::GetInstance()->SetMouseLock(false);
}

void ConfirmScene::Load(void)
{
	// 二重に読み込まれてもボタンや画像が増えないようにする
	Release();

	// 3コマに分けて読み込む
	LoadDivGraph(
		CONFIRM_IMAGE_PATH,
		IMAGE_COUNT, IMAGE_COUNT_X, IMAGE_COUNT_Y,
		IMAGE_WIDTH, IMAGE_HEIGHT,
		imageHandles_.data());

	// ボタンの追加（DEFAULT_SELECT_INDEX と順番を合わせる）
	AddButton(MENU_TYPE::YES, YES_RECT);
	AddButton(MENU_TYPE::NO, NO_RECT);
}

void ConfirmScene::LoadEnd(void)
{
	Init();
}

void ConfirmScene::Update(void)
{
	if (InputManager::GetInstance()->IsActionUp(INPUT_INFO::ACTION::CANCEL))
	{
		AudioManager::GetInstance()->PlaySE(SOUND_ID::SYS_BUTTON_CANCEL);
		Execute(MENU_TYPE::NO);
		return;
	}

	// 選択処理
	UpdateSelect();

	// 選択したものを実行
	Decide();
}

void ConfirmScene::Draw(void)
{
	// コマの並びは 未選択(0)・はい(1)・いいえ(2)
	// selectIndex_ は 未選択(-1)・はい(0)・いいえ(1) なので、1つずらすと一致する
	int imageIndex = selectIndex_ + 1;

	DrawGraph(0, 0, imageHandles_[imageIndex], true);
}

void ConfirmScene::Release(void)
{
	menuButtons_.clear();

	for (int& imageHandle : imageHandles_)
	{
		DeleteGraph(imageHandle);
		imageHandle = INVALID_HANDLE;
	}
}

void ConfirmScene::AddButton(MENU_TYPE type, const RECT& rect)
{
	menuButtons_.push_back({ type, rect });
}

void ConfirmScene::UpdateSelect(void)
{
	// キーボード・パッド
	SelectByAction();

	// マウス
	SelectByMouse();
}

void ConfirmScene::SelectByAction(void)
{
	if (menuButtons_.empty()) return;

	bool isLeftPressed = InputManager::GetInstance()->IsActionDown(INPUT_INFO::ACTION::UI_MOVE_LEFT);
	bool isRightPressed = InputManager::GetInstance()->IsActionDown(INPUT_INFO::ACTION::UI_MOVE_RIGHT);

	// 未選択のときは、キーを押したら初期位置を選ぶだけにする
	if (selectIndex_ == NO_SELECT_INDEX)
	{
		if (!isLeftPressed && !isRightPressed) return;

		AudioManager::GetInstance()->PlaySE(SOUND_ID::SYS_SELECT);
		selectIndex_ = DEFAULT_SELECT_INDEX;
		return;
	}

	int buttonCount = static_cast<int>(menuButtons_.size());

	// 右へ（いいえ）
	if (isRightPressed && selectIndex_ < buttonCount - 1)
	{
		AudioManager::GetInstance()->PlaySE(SOUND_ID::SYS_SELECT);
		selectIndex_++;
	}

	// 左へ（はい）
	if (isLeftPressed && selectIndex_ > 0)
	{
		AudioManager::GetInstance()->PlaySE(SOUND_ID::SYS_SELECT);
		selectIndex_--;
	}
}

void ConfirmScene::SelectByMouse(void)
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

void ConfirmScene::Decide(void)
{
	if (menuButtons_.empty()) return;

	if (selectIndex_ == NO_SELECT_INDEX) return;

	if (!IsDecidedByAction() && !IsDecidedByMouse()) return;

	AudioManager::GetInstance()->PlaySE(SOUND_ID::SYS_BUTTON_DECIDE);
	Execute(menuButtons_[selectIndex_].menuType_);
}

bool ConfirmScene::IsDecidedByAction(void)
{
	// 左クリックは IsDecidedByMouse で判定するので、ここでは決定にしない
	if (InputManager::GetInstance()->IsMouseUp(INPUT_INFO::MouseBtn::LEFT)) return false;

	return InputManager::GetInstance()->IsActionUp(INPUT_INFO::ACTION::DECIDE);
}

bool ConfirmScene::IsDecidedByMouse(void)
{
	if (!InputManager::GetInstance()->IsActionUp(INPUT_INFO::ACTION::DECIDE)) return false;

	if (selectIndex_ == NO_SELECT_INDEX) return false;

	int mouseX, mouseY;
	GetMousePoint(&mouseX, &mouseY);

	// 選択中のボタンの上でクリックしたときだけ決定
	return Collision2D::HitPointRect(mouseX, mouseY, menuButtons_[selectIndex_].rect_);
}

void ConfirmScene::Execute(MENU_TYPE type)
{
	switch (type)
	{
	case MENU_TYPE::YES:
		SceneManager::GetInstance()->GameEnd();
		break;

	case MENU_TYPE::NO:
		// 呼び出し元（タイトル・ポーズ）に戻る
		SceneManager::GetInstance()->PopScene();
		break;

	default:
		break;
	}
}

bool ConfirmScene::IsMouseMoved(void)
{
	auto move = InputManager::GetInstance()->GetMouseMove();

	if (move.x != 0.0f) return true;
	if (move.y != 0.0f) return true;

	return false;
}

int ConfirmScene::FindHoveredButtonIndex(int mouseX, int mouseY) const
{
	int buttonCount = static_cast<int>(menuButtons_.size());

	for (int buttonIndex = 0; buttonIndex < buttonCount; buttonIndex++)
	{
		if (Collision2D::HitPointRect(mouseX, mouseY, menuButtons_[buttonIndex].rect_)) return buttonIndex;
	}

	return NO_SELECT_INDEX;
}