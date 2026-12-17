#pragma once
#include <vector>
#include <memory>
#include "../../Common/State/StateContext.h"
#include "../../Common/Health/Health.h"
#include "../../Common/Attack/AttackController.h"
#include "../../Common/Attack/AttackParam.h"
#include "../../Common/Bone/BoneSegment.h"
#include "../../Collider/Pushbox.h"
#include "../ActorBase.h"
#include "State/BossState.h"
#include "Action/BossAttackAction.h"
#include "BossAttackSelector.h"
#include "ColliderPart.h"
#include "BossFireball.h"
#include "../../../Effect/EffectInfo.h"

class Player;
class HitStop;
class CameraShake;
class DamageNumberManager;

class Boss : public ActorBase
{
public:

	// アニメーション種別
	enum class ANIM_TYPE
	{
		BITE,
		BITE_LEAP,
		DEATH,
		FIRE_BALL,
		FLY_FIRE,
		IDLE_1,
		IDLE_2,
		IDLE_3,
		IMPACT_STRONG,
		IMPACT_WEAK,
		REPOSE,
		ROAR,
		RUN,
		TAIL_1,
		TAIL_2,
		TAKEOFF,
		TOLAND,
		TURNLEFT,
		TURNRIGHT,
		WALK,

		MAX,
	};

	// コンストラクタ
	Boss(Player* player, HitStop* hitStop, CameraShake* shake, DamageNumberManager* damage);

	// デストラクタ
	~Boss(void) override;

	// 更新
	void Update(void) override;

	// 描画
	void Draw(void) override;

	// アニメーションの取得
	AnimationController* GetAnimationController(void) const { return animationController_; }

	// ヘルスの取得
	const Health& GetHealth(void) const { return health_; }

	// 攻撃が当たりそうなときに呼ばれる
	bool OnHit(const HitInfo& hitInfo) override;

	// 倒れたか
	bool IsDead(void) const;

	// 攻撃開始
	void StartAttack(void);

	// 攻撃終了
	void EndAttack(void);

	// 自分の攻撃が当たったときに呼ばれる
	void OnAttackHit(void) override;

	// 攻撃の判定
	const AttackController& GetAttackController(void) const { return attackController_; }

	// 部位の食らい判定をまとめて取得
	std::vector<const Hurtbox*> GetHurtboxes(void) const;

	// 押し出し用のカプセルをまとめて取得
	std::vector<const Pushbox*> GetPushboxes(void) const;

	// 攻撃を選ぶ
	bool SelectAttack(void);

	// 攻撃判定のオン・オフ
	void SetAttackActive(bool isActive);

	// 今の攻撃データ
	const AttackParam& GetCurrentAttackParam(void) const { return attackParams_[static_cast<int>(nextAttackId_)]; }

	// 今の攻撃の動き
	BossAttackAction* GetCurrentAction(void) const { return attackActions_[static_cast<int>(nextAttackId_)].get(); }

	// プレイヤーの方へ振り向くか
	bool ShouldTurnToPlayer(void) const;

	// プレイヤーの方向を見る
	void FacePlayer(void);

	// プレイヤーとボスとの距離を測る
	float CalcDistanceToPlayer(void) const;

	// ボスから見て、プレイヤーがどちら側にいるか
	TARGET_SIDE CalcSideToPlayer(void) const;

	// 回転
	void RotateMoveDir(float addRad);

	// プレイヤーが倒れているか
	bool IsPlayerKnockedDown(void) const;

	// 火の玉を撃つ
	void ShootFireball(void);

	// 口の炎を出す（火の玉の予備動作）
	void StartMouthFire(EFFECT_ID effectId);

	// 口の炎を消す
	void StopMouthFire(void);

	// 火の玉を取得
	std::vector<std::unique_ptr<BossFireball>>& GetFireballs(void) { return fireballs_; }

	// 今の正面からプレイヤーまでの角度
	float CalcTurnRadToPlayer(void) const;

	// 旋回アニメが腰を左右に回した角度
	float GetAnimTurnRad(void) const;

	// 体の向きを、補間せずに今の向きへすぐ合わせる
	void SnapAngleToMoveDir(void);

	// 怯みが終わったときの後片付け
	void EndFlinch(void);

	// 怒っているか
	bool IsRage(void) const { return isRage_; }

	// 怒りゲージが満タンになり、次の待機で吠える予定か
	bool IsRoarPending(void) const { return isRoarPending_; }

	// 吠える予定を取り消す（吠え始めたときに呼ぶ）
	void ClearRoarPending(void) { isRoarPending_ = false; }

	// 怒り始める（吠えて口を開けたときに呼ぶ）
	void StartRage(void);

	// 今の攻撃の溜めのフレーム数（怒り中は短くなる）
	int GetWindupFrame(void) const;

	// 今の攻撃の溜めのアニメの速さ（怒り中は速くなる）
	float GetWindupAnimRate(void) const;

	// 今の攻撃の隙のフレーム数（怒り中の1回目は短くなる）
	int GetRecoveryFrame(void) const;

	// 攻撃の隙が終わったときに呼ぶ（怒り中なら、続けてもう1回攻撃するか決める）
	void OnAttackFinished(void);

	// 待機の待ち時間を飛ばすか（呼ぶと印は消える）
	bool ConsumeSkipIdleWait(void);

	// カメラシェイクの取得
	CameraShake* GetCameraShake(void) const { return cameraShake_; }

protected:

	// リソースロード
	void InitLoad(void) override;

	// 大きさ、回転、座標の初期化
	void InitTransform(void) override;

	// アニメーションの初期化
	void InitAnimation(void) override;

	// 当たり判定の作成
	void InitCollider(void) override;

	// 初期化後の個別処理
	void InitPost(void) override;

private:

	// プレイヤー
	Player* player_;

	// ヒットストップ
	HitStop* hitStop_;

	// カメラシェイク
	CameraShake* cameraShake_;

	// ダメージの数字
	DamageNumberManager* damageNumbers_;

	// ヘルス
	Health health_;

	// ステートを管理
	StateContext<Boss, BOSS_STATE> state_;

	// 攻撃の判定
	AttackController attackController_;

	// 攻撃ごとのデータ
	AttackParam attackParams_[static_cast<int>(BOSS_ATTACK_ID::MAX)];

	// 攻撃ごとの動き
	std::unique_ptr<BossAttackAction> attackActions_[static_cast<int>(BOSS_ATTACK_ID::MAX)];

	// 攻撃を決めるセレクター
	BossAttackSelector attackSelector_;

	// 次に出す攻撃
	BOSS_ATTACK_ID nextAttackId_;

	// 怯みゲージ
	Gauge flinchGauge_;

	// 怒りゲージ
	Gauge rageGauge_;

	// 怒っているか
	bool isRage_;

	// 怒りゲージが満タンになり、次の待機で吠える予定か
	bool isRoarPending_;

	// 怒りが終わるまでの残りフレーム
	int rageFrame_;

	// 今の攻撃が、怒り中に続けて出した2回目か
	bool isChainAttack_;

	// 次の待機で、待ち時間を飛ばすか
	bool isSkipIdleWait_;

	// 体の赤さ（0で元の色、1で怒りの色）
	float rageTintRate_;

	// 部位の当たり判定
	std::vector<std::unique_ptr<ColliderPart>> parts_;

	// 押し出し用のカプセル
	std::vector<std::unique_ptr<Pushbox>> pushboxes_;

	// 攻撃ごとの判定ボーン
	std::vector<BoneSegment> attackSegments_[static_cast<int>(BOSS_ATTACK_ID::MAX)];

	// 火の玉
	std::vector<std::unique_ptr<BossFireball>> fireballs_;

	// ボスから見たターゲットの位置
	TARGET_SIDE targetSide_;

	// 火の玉を出す口のフレーム番号
	int mouthFrameIndex_;

	// 口の炎の数（口の両端）
	static constexpr int MOUTH_FIRE_NUM = 2;

	// 口の炎エフェクトの再生ハンドル（出していなければ -1）
	int mouthFireHandles_[MOUTH_FIRE_NUM];

	// 部位の初期化
	void InitParts(void);

	// 押し出し用のカプセルの初期化
	void InitPushboxes(void);

	// HPが0になったときに呼ぶ
	void OnDead(void);

	// 攻撃データの初期化
	void InitAttackParam(void);

	// 攻撃の判定のボーンを全部の攻撃分準備
	void InitAttackSegments(void);

	// 1つの攻撃の判定のボーンを準備
	void InitSegmentsOfAttack(int attackIndex);

	// 今の攻撃のカプセルをボーンの位置に合わせる
	void UpdateAttackCapsules(void);

	// 火の玉の更新
	void UpdateFireballs(void);

	// 口の炎を口の位置に合わせる
	void UpdateMouthFire(void);

	// 口の炎を出す位置（index 番目の口の端）を計算する
	VECTOR CalcMouthFirePos(int index) const;

	// 攻撃を受けた部位を探す
	ColliderPart* FindPart(const Hurtbox* hurtbox);

	// 部位に当たったときのゲージ処理
	void AddPartDamage(ColliderPart* part, float damage, const VECTOR& hitPos);

	// 怒りゲージにダメージを溜める
	void AddRageDamage(float damage);

	// 怒りの更新（時間で解除）
	void UpdateRage(void);

	// 怒りを解除する
	void EndRage(void);
};