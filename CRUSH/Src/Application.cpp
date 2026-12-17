#include <DxLib.h>
#include <EffekseerForDXLib.h>
#include "Common/System/FpsControl.h"
#include "Input/InputManager.h"
#include "Scene/SceneManager.h"
#include "Audio/AudioManager.h"
#include "Resource/ResourceManager.h"
#include "Effect/EffectManager.h"

#include "Application.h"

Application* Application::instance_ = nullptr;

const std::string Application::PATH_MODEL = "Data/Model/";
const std::string Application::PATH_IMAGE = "Data/Image/";
const std::string Application::PATH_EFFECT = "Data/Effect/";
const std::string Application::PATH_SHADER = "Data/Shader/";

Application::Application(void)
	:
	isInitFail_(false),
	isReleaseFail_(false),
	fps_(nullptr)
{
}

Application::~Application(void)
{
}

void Application::Init(void)
{

	// アプリケーションの初期設定
	SetWindowText("CRUSH");

	// ウィンドウ関連
	SetGraphMode(SCREEN_SIZE_X, SCREEN_SIZE_Y, 32);
	ChangeWindowMode(false);

	// DxLibの初期化
	SetUseDirect3DVersion(DX_DIRECT3D_11);

	// 画面モードを変えても、エフェクシアの設定が消えないようにする
	SetChangeScreenModeGraphicsSystemResetFlag(FALSE);

	isInitFail_ = false;
	if (DxLib_Init() == -1)
	{
		isInitFail_ = true;
		return;
	}

	// エフェクシアの初期化
	if (Effekseer_Init(8000) == -1)
	{
		isInitFail_ = true;
		return;
	}

	// デバイスが失われた時にエフェクシアを復元する
	Effekseer_SetGraphicsDeviceLostCallbackFunctions();

	// エフェクト管理の初期化
	EffectManager::CreateInstance();

	// 描画先画面を裏にする
	SetDrawScreen(DX_SCREEN_BACK);

	// キー制御初期化
	SetUseDirectInputFlag(true);
	InputManager::CreateInstance();
	InputManager::GetInstance()->Init();

	// サウンド管理初期化
	AudioManager::CreateInstance();
	AudioManager::GetInstance()->Init();
	AudioManager::GetInstance()->LoadSceneSound(LoadScene::SYSTEM);

	// リソース管理初期化
	ResourceManager::CreateInstance();
	ResourceManager::GetInstance()->Init();

	// シーン管理初期化
	SceneManager::CreateInstance();
	SceneManager::GetInstance()->Init();

	// FPS初期化
	fps_ = new FpsControl;
	fps_->Init();
}

// ゲームループ
void Application::Run(void)
{
	// ゲームループ
	while (ProcessMessage() == 0 && !SceneManager::GetInstance()->GetGameEnd())
	{
		// フレームレート更新
		// 1/60秒経過していないなら再ループさせる
		if (!fps_->UpdateFrameRate()) continue;

		// 画面を初期化
		ClearDrawScreen();

		// 入力制御更新
		InputManager::GetInstance()->Update();

		// シーン管理更新
		SceneManager::GetInstance()->Update();
		
		// シーン管理描画
		SceneManager::GetInstance()->Draw();

		// フレームレート計算
		fps_->CalcFrameRate();
		
		// フレームレート描画
		fps_->DrawFrameRate();

		ScreenFlip();
	}
}

void Application::Delete(void)
{
	// シーン管理解放・削除
	SceneManager::GetInstance()->Delete();
	SceneManager::DeleteInstance();

	// エフェクト管理削除
	EffectManager::DeleteInstance();

	// リソース管理削除
	ResourceManager::DeleteInstance();

	// サウンド削除
	AudioManager::GetInstance()->DeleteSceneSound(LoadScene::SYSTEM);
	AudioManager::GetInstance()->DeleteAll();
	AudioManager::DeleteInstance();

	// 入力制御削除
	InputManager::DeleteInstance();

	// フレームレート解放
	delete fps_;

	// エフェクシアの終了
	Effkseer_End();

	// DxLib終了
	if (DxLib_End() == -1)
	{
		isReleaseFail_ = true;
	}
}