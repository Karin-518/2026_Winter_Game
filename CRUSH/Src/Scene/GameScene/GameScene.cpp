#include <DxLib.h>
#include "../../Application.h"
#include "../../Audio/AudioManager.h"
#include "../../Input/InputManager.h"
#include "../../Effect/EffectManager.h"
#include "../../Resource/ResourceManager.h"
#include "../../Camera/Camera.h"
#include "../../Object/Actor/Player/Player.h"
#include "../../Object/Actor/Enemy/Boss.h"
#include "../../Object/Actor/Stage/Stage.h"
#include "../../Object/Common/HitStop/HitStop.h"
#include "../../Object/Common/CameraShake/CameraShake.h"
#include "../../Object/Actor/SkyDome/SkyDome.h"
#include "../../Renderer/PostProcess.h"
#include "../../UI/DamageNumber/DamageNumberManager.h"
#include "../SceneManager.h"
#include "../PauseScene/PauseScene.h"
#include "../TitleScene/TitleScene.h"
#include "../GameOver/GameOver.h"
#include "../GameClear/GameClear.h"

#include "GameScene.h"

namespace
{
	// ビネットの強さ
	constexpr float NORMAL_VIGNETTE_POWER = 0.0f;
	constexpr float DAMAGE_VIGNETTE_POWER = 0.3f;

	// 操作ガイドの画像サイズ
	constexpr int GUIDE_SIZE_X = 190;

	// 操作ガイドの表示位置のオフセット
	constexpr int GUIDE_OFFSET = 10;
}

GameScene::GameScene(void)
	:
	camera_(nullptr),
	stage_(nullptr),
	player_(nullptr),
	boss_(nullptr),
	hitStop_(nullptr),
	cameraShake_(nullptr),
	skyDome_(nullptr),
	screen3D_(-1),
	postProcess_(nullptr),
	guideKeyImg_(-1),
	guidePadImg_(-1),
	currentGuide_(-1),
	bossNameImg_(-1),
	damageNumbers_(nullptr)
{
}

GameScene::~GameScene(void)
{
}

void GameScene::Init(void)
{
	// カメラの初期化
	camera_->Init();

	// ステージ初期化
	stage_->Init();

	// プレイヤー初期化
	player_->Init();

	// ボス初期化
	boss_->Init();

	// スカイドームの初期化
	skyDome_->Init();

	SetLightDirection({ -0.5f, -0.9f, 0.5f });
	SetLightDifColor({ 0.6f, 0.6f, 0.6f });
	SetLightAmbColor({ 0.2f, 0.2f, 0.2f });
	SetGlobalAmbientLight({ 0.1f, 0.1f, 0.1f });
}

void GameScene::Load(void)
{
	// サウンド読みこみ
	AudioManager::GetInstance()->LoadSceneSound(LoadScene::GAME);

	// 生成処理
	cameraShake_ = new CameraShake();			// カメラシェイクの生成
	camera_ = new Camera(cameraShake_);			// カメラの生成
	hitStop_ = new HitStop();					// ヒットストップの生成
	stage_ = new Stage();						// ステージの生成
	player_ = new Player(camera_, hitStop_, cameraShake_);	// プレイヤーの生成]
	damageNumbers_ = new DamageNumberManager();				// ダメージの数字の生成
	boss_ = new Boss(player_, hitStop_, cameraShake_, damageNumbers_);		// 敵の生成
	skyDome_ = new SkyDome();					// スカイドームの生成

	// カメラモード変更
	camera_->SetFollow(player_);
	camera_->SetLookTarget(boss_);
	camera_->ChangeMode(Camera::MODE::FOLLOW);

	// ステージの読み込み
	stage_->Load();

	// プレイヤーの読み込み
	player_->Load();

	// ボスの読み込み
	boss_->Load();

	// スカイドームの読み込み
	skyDome_->Load();

	guideKeyImg_ = ResourceManager::GetInstance()->Load(ResourceManager::SRC::GUIDE_KEYBOARD).GetHandleId();
	guidePadImg_ = ResourceManager::GetInstance()->Load(ResourceManager::SRC::GUIDE_PAD).GetHandleId();
	bossNameImg_ = ResourceManager::GetInstance()->Load(ResourceManager::SRC::BOSS_NAME).GetHandleId();
}

void GameScene::LoadEnd(void)
{
	// カメラの初期化
	camera_->Init();

	// ステージ初期化
	stage_->LoadEnd();

	// プレイヤー初期化
	player_->LoadEnd();

	// ボス初期化
	boss_->LoadEnd();

	// ダメージの数字の初期化
	damageNumbers_->Init();

	// ボスのHPバーの設定
	GaugeBarParam bossHpBarParam;
	bossHpBarParam.posX = 200;
	bossHpBarParam.posY = 580;
	bossHpBarParam.width = 600;
	bossHpBarParam.height = 0;
	bossHpBarParam.frameHandle = ResourceManager::GetInstance()->Load(ResourceManager::SRC::GAUGE_FRAME).GetHandleId();
	bossHpBarParam.barHandle = ResourceManager::GetInstance()->Load(ResourceManager::SRC::GAUGE_BAR_RED).GetHandleId();
	bossHpBarParam.barAreaX = 38;
	bossHpBarParam.barAreaY = 14;
	bossHpBarParam.barAreaWidth = 524;
	bossHpBarParam.barAreaHeight = 25;
	bossHpBar_.Init(bossHpBarParam);

	// プレイヤーのHPバーの設定
	GaugeBarParam playerHpBarParam;
	playerHpBarParam.posX = 20;
	playerHpBarParam.posY = 20;
	playerHpBarParam.width = 300;
	playerHpBarParam.height = 0;
	playerHpBarParam.frameHandle = ResourceManager::GetInstance()->Load(ResourceManager::SRC::GAUGE_FRAME).GetHandleId();
	playerHpBarParam.barHandle = ResourceManager::GetInstance()->Load(ResourceManager::SRC::GAUGE_BAR_GREEN).GetHandleId();
	playerHpBarParam.barAreaX = 38;			// ボスと同じ数字でOK
	playerHpBarParam.barAreaY = 14;
	playerHpBarParam.barAreaWidth = 524;
	playerHpBarParam.barAreaHeight = 25;
	playerHpBar_.Init(playerHpBarParam);

	// プレイヤーのスタミナバーの設定
	GaugeBarParam staminaBarParam;
	staminaBarParam.posX = 20;
	staminaBarParam.posY = 45;
	staminaBarParam.width = 240;
	staminaBarParam.height = 0;
	staminaBarParam.frameHandle = ResourceManager::GetInstance()->Load(ResourceManager::SRC::GAUGE_FRAME).GetHandleId();
	staminaBarParam.barHandle = ResourceManager::GetInstance()->Load(ResourceManager::SRC::GAUGE_BAR_YELLOW).GetHandleId();
	staminaBarParam.barAreaX = 38;
	staminaBarParam.barAreaY = 14;
	staminaBarParam.barAreaWidth = 524;
	staminaBarParam.barAreaHeight = 25;
	staminaBarParam.useTrail = false;	// スタミナは減った分を残さない
	playerStaminaBar_.Init(staminaBarParam);

	// スカイドームの初期化
	skyDome_->LoadEnd();

	// ステージの当たり判定ができた後に登録する
	RegisterStageCollider();

	// 攻撃と食らい判定を登録
	RegisterCollision();

	// 体同士の押し出しの相手を登録
	RegisterPushTargets();

	AudioManager::GetInstance()->PlayBGM(SOUND_ID::BGM_BATTLE);

	// エフェクトの読み込み
	EffectManager::GetInstance()->Load();

	// 3D用の画面とポストエフェクト
	CreateScreen3D();
	postProcess_ = new PostProcess();
}

void GameScene::Update(void)
{
	if (InputManager::GetInstance()->IsActionUp(INPUT_INFO::ACTION::PAUSE))
	{
		AudioManager::GetInstance()->PlaySE(SOUND_ID::SYS_BUTTON_CANCEL);

		// ポーズシーンへ
		SceneManager::GetInstance()->PushScene(std::make_shared<PauseScene>());
		InputManager::GetInstance()->StopPadVibration();
		return;
	}

#ifdef _DEBUG

	if (CheckHitKey(KEY_INPUT_C))
	{
		// ゲームクリア画面へ
		SceneManager::GetInstance()->ChangeScene(std::make_shared<GameClear>());
		return;
	}

	if (CheckHitKey(KEY_INPUT_O))
	{
		// ゲームオーバー画面へ
		SceneManager::GetInstance()->ChangeScene(std::make_shared<GameOver>());
		return;
	}
#endif //_DEBUG

	// 現在の操作ガイドがどちらか
	currentGuide_ = guidePadImg_;
	if (InputManager::GetInstance()->GetActiveDevice() == InputManager::ActiveDevice::KEY_MOUSE)
	{
		currentGuide_ = guideKeyImg_;
	}

	// ステージ更新
	stage_->Update();

	// エフェクトの更新
	EffectManager::GetInstance()->Update();

	hitStop_->Update();

	// プレイヤー更新
	player_->Update();

	// ビネット
	UpdateDamageVignette();
	postProcess_->Update();

	// ボス更新
	boss_->Update();

	// スカイドームの更新
	skyDome_->Update();

	// 攻撃の命中
	collisionManager_.Update();

	// ダメージの数字の更新
	damageNumbers_->Update();

	// UIの更新
	playerHpBar_.Update(player_->GetHealth().GetHpGauge().GetRate());
	bossHpBar_.Update(boss_->GetHealth().GetHpGauge().GetRate());
	playerStaminaBar_.Update(player_->GetStaminaGauge().GetRate());

	// カメラシェイクの更新
	cameraShake_->Update();

	// カメラの更新
	camera_->Update();

	// 勝敗がついていたら、何もしない
	if (CheckBattleEnd()) return;
}

void GameScene::Draw(void)
{
	// 3D用の画面に描く
	Draw3D();

	// 裏画面にエフェクトをかけて描く
	SetDrawScreen(DX_SCREEN_BACK);
	postProcess_->Draw(screen3D_);

	// UIを描く（UIにエフェクトはかけない）
	DrawUI();
}

void GameScene::Release(void)
{
	// 再生中のエフェクトを止める
	EffectManager::GetInstance()->StopAll();

	InputManager::GetInstance()->StopPadVibration();

	// 登録を外してから、アクターを消す
	collisionManager_.Clear();

	// ダメージの数字の解放
	damageNumbers_->Release();
	delete damageNumbers_;
	damageNumbers_ = nullptr;

	// ボス解放
	boss_->Release();
	delete boss_;
	boss_ = nullptr;

	// プレイヤー解放
	player_->Release();
	delete player_;
	player_ = nullptr;

	// ステージ解放
	stage_->Release();
	delete stage_;
	stage_ = nullptr;

	// カメラシェイク
	delete cameraShake_;
	cameraShake_ = nullptr;

	// ヒットストップの解放
	delete hitStop_;
	hitStop_ = nullptr;

	// カメラの解放
	camera_->Release();
	delete camera_;
	camera_ = nullptr;

	// スカイドームの解放
	skyDome_->Release();
	delete skyDome_;
	skyDome_ = nullptr;

	// ポストエフェクトと3D用の画面の解放
	delete postProcess_;
	postProcess_ = nullptr;
	DeleteGraph(screen3D_);
	screen3D_ = -1;

	guideKeyImg_ = -1;
	guidePadImg_ = -1;
	currentGuide_ = -1;
	bossNameImg_ = -1;

	// 音の解放
	AudioManager::GetInstance()->DeleteSceneSound(LoadScene::GAME);
}

void GameScene::Draw3D(void)
{
	SetDrawScreen(screen3D_);
	ClearDrawScreen();

	// カメラの描画更新
	camera_->SetBeforeDraw();

	// スカイドーム描画
	skyDome_->Draw();

	// ステージ描画
	stage_->Draw();

	// プレイヤー描画
	player_->Draw();

	// ボス描画
	boss_->Draw();

	// エフェクトの描画
	EffectManager::GetInstance()->Draw();

	// デバッグ描画
	camera_->DrawDebug();
}

void GameScene::DrawUI(void)
{
	// カメラをもう一度設定
	camera_->SetBeforeDraw();

	// ダメージの数字
	damageNumbers_->Draw();

	playerHpBar_.Draw();
	playerStaminaBar_.Draw();
	bossHpBar_.Draw();
	DrawGraph(255, 570, bossNameImg_, true);

	int x = Application::SCREEN_SIZE_X - GUIDE_SIZE_X - GUIDE_OFFSET;
	int y = GUIDE_OFFSET;
	DrawGraph(x, y, currentGuide_, true);
}

void GameScene::UpdateDamageVignette(void)
{
	if (player_->IsDamaged())
	{
		postProcess_->SetVignettePower(DAMAGE_VIGNETTE_POWER);
		return;
	}

	postProcess_->SetVignettePower(NORMAL_VIGNETTE_POWER);
}

void GameScene::CreateScreen3D(void)
{
	// 今の設定を覚えておく
	int prevFloatFlag = GetDrawValidFloatTypeGraphCreateFlag();
	int prevChannelNum = GetCreateDrawValidGraphChannelNum();
	int prevBitDepth = GetCreateGraphChannelBitDepth();

	SetDrawValidFloatTypeGraphCreateFlag(TRUE);
	SetCreateDrawValidGraphChannelNum(4);
	SetCreateGraphChannelBitDepth(16);

	screen3D_ = MakeScreen(Application::SCREEN_SIZE_X, Application::SCREEN_SIZE_Y, false);

	SetDrawValidFloatTypeGraphCreateFlag(prevFloatFlag);
	SetCreateDrawValidGraphChannelNum(prevChannelNum);
	SetCreateGraphChannelBitDepth(prevBitDepth);
}

void GameScene::RegisterStageCollider(void)
{
	const ColliderModel* stageCollider = stage_->GetCollider();

	// プレイヤーに登録
	player_->AddGroundModel(stageCollider);
	player_->AddWallModel(stageCollider);

	// ボスに登録
	boss_->AddGroundModel(stageCollider);
	boss_->AddWallModel(stageCollider);

	// カメラに登録(カメラは地面だけ)
	camera_->AddHitStage(stageCollider);

	// 移動範囲を登録
	player_->SetStageArea(stage_);
	boss_->SetStageArea(stage_);
}

bool GameScene::CheckBattleEnd(void)
{
	// ボスを先に見る
	// 相打ちはクリア判定
	if (boss_->IsDead())
	{
		SceneManager::GetInstance()->ChangeScene(std::make_shared<GameClear>());
		return true;
	}

	if (!player_->IsDead()) return false;

	SceneManager::GetInstance()->ChangeScene(std::make_shared<GameOver>());
	return true;
}

void GameScene::RegisterCollision(void)
{
	// 攻撃
	collisionManager_.AddAttack(&player_->GetAttackController(), player_, ColliderBase::TAG::PLAYER);
	collisionManager_.AddAttack(&boss_->GetAttackController(), boss_, ColliderBase::TAG::ENEMY);

	// ボスの火の玉
	collisionManager_.AddFireballs(&boss_->GetFireballs());

	// 食らい判定
	collisionManager_.AddHurtbox(player_->GetHurtbox());

	for (const Hurtbox* hurtbox : boss_->GetHurtboxes())
	{
		collisionManager_.AddHurtbox(hurtbox);
	}
}

void GameScene::RegisterPushTargets(void)
{
	// プレイヤーだけをボスの体から押し出す（ボスは重いので押されない）
	for (const Pushbox* pushbox : boss_->GetPushboxes())
	{
		player_->AddPushTarget(pushbox);
	}
}