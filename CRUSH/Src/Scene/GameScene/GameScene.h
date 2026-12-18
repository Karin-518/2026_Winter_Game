#pragma once
#include "../SceneBase.h"
#include "../../UI/GaugeBar/GaugeBar.h"
#include "../../Object/Collider/CollisionManager.h"

class Camera;
class Stage;
class Player;
class Boss;
class HitStop;
class CameraShake;
class SkyDome;
class PostProcess;
class DamageNumberManager;

class GameScene : public SceneBase
{
public:

	// コンストラクタ
	GameScene(void);

	// デストラクタ
	~GameScene(void) override;

	// 初期化
	void Init(void) override;

	// 読み込み
	void Load(void) override;
	
	// 読み込み後の処理
	void LoadEnd(void) override;
	
	// 更新
	void Update(void) override;
	
	// 描画
	void Draw(void) override;
	
	// 解放
	void Release(void) override;

private:

	// カメラ
	Camera* camera_;

	// ステージ
	Stage* stage_;

	// プレイヤー
	Player* player_;

	// ボス
	Boss* boss_;

	// プレイヤーのHPバー
	GaugeBar playerHpBar_;

	// プレイヤーのスタミナバー
	GaugeBar playerStaminaBar_;

	// ボスのHPバー
	GaugeBar bossHpBar_;

	// ヒットストップ
	HitStop* hitStop_;

	// カメラシェイク
	CameraShake* cameraShake_;

	// スカイドーム
	SkyDome* skyDome_;

	// 攻撃と食らい判定の当たり
	CollisionManager collisionManager_;

	// 3D用の画面
	int screen3D_;

	// ポストエフェクト
	PostProcess* postProcess_;

	int guideKeyImg_;
	int guidePadImg_;
	int currentGuide_;
	int bossNameImg_;

	// ボスのダメージの数字
	DamageNumberManager* damageNumbers_;

	// 3Dを描く
	void Draw3D(void);

	// UIを描く
	void DrawUI(void);

	// 被弾中はビネットを強くする
	void UpdateDamageVignette(void);

	// 3D用の画面を小数形式で作る
	void CreateScreen3D(void);

	// ステージの当たり判定を、アクターとカメラに登録する
	void RegisterStageCollider(void);

	// バトルが終わったかどうか確認
	bool CheckBattleEnd(void);

	// 攻撃と食らい判定を登録
	void RegisterCollision(void);

	// 体同士の押し出しの相手を登録
	void RegisterPushTargets(void);
};