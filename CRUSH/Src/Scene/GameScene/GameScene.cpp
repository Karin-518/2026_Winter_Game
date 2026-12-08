#include <DxLib.h>
#include "../../Application.h"
#include "../../Audio/AudioManager.h"
#include "../../Input/InputManager.h"
#include "../../Effect/EffectManager.h"
#include "../../Camera/Camera.h"
#include "../../Object/Actor/Player/Player.h"
#include "../../Object/Actor/Enemy/Boss.h"
#include "../../Object/Actor/Stage/Stage.h"
#include "../../Object/Common/HitStop/HitStop.h"
#include "../../Object/Actor/SkyDome/SkyDome.h"
#include "../SceneManager.h"
#include "../PauseScene/PauseScene.h"
#include "../TitleScene/TitleScene.h"
#include "../GameOver/GameOver.h"
#include "../GameClear/GameClear.h"
#include "../../Shader/Shader.h"

#include "GameScene.h"

GameScene::GameScene(void)
	:
	camera_(nullptr),
	stage_(nullptr),
	player_(nullptr),
	boss_(nullptr),
	hitStop_(nullptr),
	skyDome_(nullptr)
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

	skyDome_->Init();
}

void GameScene::Load(void)
{
	// サウンド読みこみ
	AudioManager::GetInstance()->LoadSceneSound(LoadScene::GAME);

	// 生成処理
	camera_ = new Camera();				// カメラの生成
	hitStop_ = new HitStop();
	stage_ = new Stage();				// ステージの生成
	player_ = new Player(camera_, hitStop_);		// プレイヤーの生成
	boss_ = new Boss(player_, hitStop_);			// 敵の生成
	skyDome_ = new SkyDome();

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

	skyDome_->Load();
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
}

void GameScene::Update(void)
{
	if (InputManager::GetInstance()->IsActionUp(INPUT_INFO::ACTION::PAUSE))
	{
		AudioManager::GetInstance()->PlaySE(SOUND_ID::SYS_BUTTON_CANCEL);

		// ポーズシーンへ
		SceneManager::GetInstance()->PushScene(std::make_shared<PauseScene>());
		return;
	}

#ifdef _DEBUG

	if (CheckHitKey(KEY_INPUT_C))
	{
		// ポーズシーンへ
		SceneManager::GetInstance()->ChangeScene(std::make_shared<GameClear>());
		return;
	}

	if (CheckHitKey(KEY_INPUT_O))
	{
		// ポーズシーンへ
		SceneManager::GetInstance()->ChangeScene(std::make_shared<GameOver>());
		return;
	}
#endif //_DEBUG

	// ステージ更新
	stage_->Update();

	// エフェクトの更新
	EffectManager::GetInstance()->Update();

	hitStop_->Update();

	// プレイヤー更新
	player_->Update();

	// ボス更新
	boss_->Update();

	skyDome_->Update();

	// 攻撃の命中
	collisionManager_.Update();

	playerHpBar_.Update(player_->GetHealth().GetHpGauge().GetRate());

	bossHpBar_.Update(boss_->GetHealth().GetHpGauge().GetRate());

	playerStaminaBar_.Update(player_->GetStaminaGauge().GetRate());

	// カメラの更新
	camera_->Update();

	// 勝敗がついていたら、何もしない
	if (CheckBattleEnd()) return;
}

void GameScene::Draw(void)
{
	// カメラの描画更新
	camera_->SetBeforeDraw();

	// フォグ(シェーダーを作るまでの仮)
	SetFogEnable(TRUE);
	SetFogColor(170, 190, 210);          // 空の地平線あたりの色に合わせる
	SetFogStartEnd(3500.0f, 7000.0f);    // 開始距離、完全に霧になる距離

	// ステージ描画
	stage_->Draw();

	// プレイヤー描画
	player_->Draw();

	// ボス描画
	boss_->Draw();

	skyDome_->Draw();

	// エフェクトの描画
	EffectManager::GetInstance()->Draw();

	// デバッグ描画
	camera_->DrawDebug();

	playerHpBar_.Draw();
	playerStaminaBar_.Draw();
	bossHpBar_.Draw();
	DrawString(250, 570, "BOSS", 0xffffff);
}

void GameScene::Release(void)
{
	SceneManager::GetInstance()->GetShader()->SetVignettePower(Shader::DEFAULT_VIGNETTE_POWER);

	// 再生中のエフェクトを止める
	EffectManager::GetInstance()->StopAll();

	// 登録を外してから、アクターを消す
	collisionManager_.Clear();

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

	// カメラの解放
	camera_->Release();
	delete camera_;
	camera_ = nullptr;

	skyDome_->Release();
	delete skyDome_;
	skyDome_ = nullptr;

	// 音の解放
	AudioManager::GetInstance()->DeleteSceneSound(LoadScene::GAME);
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