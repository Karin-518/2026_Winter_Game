#include <memory>
#include "../../../Audio/AudioManager.h"
#include "../../../Input/InputManager.h"
#include "../../../Effect/EffectManager.h"
#include "../../../Common/Math/Math.h"
#include "../../../Common/Math/MatrixUtility.h"
#include "../../../Camera/Camera.h"
#include "../../../Resource/ResourceManager.h"
#include "../../../Scene/SceneManager.h"
#include "../../Common/AnimationController/AnimationController.h"
#include "../../Common/Attack/HitInfo.h"
#include "../../Common/HitStop/HitStop.h"
#include "../../Common/CameraShake/CameraShake.h"
#include "../../Collider/Line/ColliderLine.h"
#include "../../Collider/Capsule/ColliderCapsule.h"
#include "State/PlayerIdleState.h"
#include "State/PlayerMoveState.h"
#include "State/PlayerAttackState.h"
#include "State/PlayerDeadState.h"
#include "State/PlayerDodgeState.h"
#include "State/PlayerHitState.h"
#include "State/PlayerKnockbackState.h"
#include "PlayerHurtbox.h"

#include "Player.h"

namespace
{
	// 初期ローカル角度
	constexpr float DEFAULT_LOCAL_ANGLE_DEG_Y = 180.0f;

	// 足元の線分の始点
	constexpr VECTOR LINE_START_POS = { 0.0f, 10.0f, 0.0f };

	// 足元の線分の終点
	constexpr VECTOR LINE_END_POS = { 0.0f, -10.0f, 0.0f };

	// 当たり判定のカプセルの開始位置
	constexpr VECTOR START_CAPSULE_POS = { 0.0f, 110.0f, 0.0f };

	// 当たり判定のカプセルの終了位置
	constexpr VECTOR END_CAPSULE_POS = { 0.0f, 30.0f, 0.0f };

	// 当たり判定のカプセルの半径
	constexpr float CAPSULE_RADIUS = 20.0f;

	// アニメーションの速度
	constexpr float ANIMATION_SPEED = 0.6f;

	// 攻撃時のアニメーションの速度
	constexpr float ATTACK_ANIMATION_SPEED = 0.8f;

	// 吹き飛びのアニメーションの速度
	constexpr float KNOCKBACK_ANIMATION_SPEED = 0.8f;

	// 起き上がりのアニメーションの速度
	constexpr float STANDING_ANIMATION_SPEED = 0.8f;

	// ダッシュのアニメーションの速度
	constexpr float SPRINT_ANIMATION_SPEED = 0.8f;

	// 回避時のアニメーションの速度
	constexpr float ROLL_ANIMATION_SPEED = 1.7f;

	// 入力値の補間値（小さいほど慣性が強い）
	constexpr float INPUT_SMOOTH = 0.25f;

	// プレイヤーの最大HP
	constexpr int MAX_HP = 100;

	// 無敵時間のフレーム
	constexpr int HIT_INVINCIBLE_FRAME = 60;

	// 攻撃アニメへのブレンドのフレーム数
	constexpr int ATTACK_BLEND_FRAME = 4;

	// コンボで次の攻撃へつなぐときのブレンドのフレーム数
	constexpr float COMBO_BLEND_FRAME = 15.0f;

	// 初期位置
	constexpr VECTOR INIT_POS = { -1673.0f, 0.0f, -1234.0f };

	// 初期の向き(Y軸、度)
	constexpr float INIT_ANGLE_DEG_Y = 73.0f;

	// のけぞりのアニメーションの速度
	constexpr float HIT_ANIMATION_SPEED = 1.5f;

	// のけぞりアニメーションへのブレンドフレーム数
	constexpr int HIT_BLEND_FRAME = 4;

	// 剣を持たせる手のフレーム名
	constexpr TCHAR HAND_FRAME_NAME[] = "mixamorig:RightHand";

	// 腰のフレーム名
	constexpr TCHAR ROOT_FRAME_NAME[] = "mixamorig:Hips";

	// 起き上がりアニメーションへのブレンドフレーム数
	constexpr int STANDING_BLEND_FRAME = 8;

	// 剣のカプセルの半径
	constexpr float SWORD_RADIUS = 15.0f;

	// 攻撃の判定リストの中で、剣のカプセルの番号
	constexpr int SWORD_VOLUME_INDEX = 0;

	// スタミナの最大値
	constexpr float MAX_STAMINA = 100.0f;

	// 1フレームで回復するスタミナ
	constexpr float STAMINA_RECOVER_PER_FRAME = 0.5f;

	// スタミナを使ってから、回復が始まるまでの待ちフレーム数
	constexpr int STAMINA_RECOVER_WAIT_FRAME = 30;

	// 回避で使うスタミナ
	constexpr float DODGE_STAMINA_COST = 25.0f;

	// ダッシュ中に1フレームで使うスタミナ
	constexpr float SPRINT_STAMINA_PER_FRAME = 0.4f;

	// 疲れた状態から戻るスタミナの割合
	constexpr float EXHAUSTED_RECOVER_RATE = 0.25f;
}

Player::Player(Camera* camera, HitStop* hitStop, CameraShake* shake)
	:
	camera_(camera),
	hitStop_(hitStop),
	cameraShake_(shake),
	health_(),
	staminaGauge_(),
	isExhausted_(false),
	attackController_(),
	state_(*this),
	attackParams_(),
	weapon_(),
	knockbackDir_(),
	knockbackSpeed_(0.0f)
{
}

Player::~Player(void)
{
}

void Player::Update(void)
{
	if (hitStop_->IsStopping()) return;

	// 無敵の残りを減らす
	health_.Update();

	// スタミナの更新
	UpdateStamina();

	// ステートの更新
	state_.Update();

	ActorBase::Update();

	// 移動が反映された位置に合わせる
	hurtbox_->Update();

	// 反映された手の位置に合わせる
	weapon_.Update();

	// 剣の刃の位置を、攻撃のカプセルに渡す
	attackController_.SetCapsulePos(
		SWORD_VOLUME_INDEX, weapon_.GetBladeRootPos(), weapon_.GetBladeTipPos());

	// 攻撃の更新
	attackController_.Update(*animationController_);
}

void Player::Draw(void)
{
	ActorBase::Draw();

	// 剣の描画
	weapon_.Draw();

#ifdef _DEBUG

	// 攻撃のカプセルと刃の芯
	attackController_.DrawDebug();
	weapon_.DrawDebug();

	hurtbox_->DrawDebug();

	DrawFormatString(
		0, 50, 0xffffff,
		"キャラ角度　 ：(%.1f, %.1f, %.1f)",
		Math::Rad2Deg(angle_.x),
		Math::Rad2Deg(angle_.y),
		Math::Rad2Deg(angle_.z)
	);

	// デバッグ表示
	DrawFormatString(0, 90, 0xffffff, "HP：%d / %d", health_.GetHp(), health_.GetMaxHp());
	DrawFormatString(0, 110, 0xffffff, "無敵：%s", health_.IsInvincible() ? "あり" : "なし");

	DrawFormatString(0, 250, 0xffffff, "スタミナ：%.1f / %.1f 疲れ：%d", staminaGauge_.GetValue(), staminaGauge_.GetMax(), isExhausted_);

#endif //_DEBUG
}

void Player::MoveByInput(float speed)
{
	// 入力の合成
	VECTOR dir = CalcInputDir();

	if (Math::EqualsVZero(dir)) return;

	dir.x = preInputDir_.x + (dir.x - preInputDir_.x) * INPUT_SMOOTH;
	dir.z = preInputDir_.z + (dir.z - preInputDir_.z) * INPUT_SMOOTH;
	preInputDir_ = dir;

	// 正規化とカメラの回転
	moveDir_ = ToWorldDir(dir);

	// 方向×スピードで移動量を作って、座標に足して移動
	pos_ = VAdd(pos_, VScale(moveDir_, speed));
}

bool Player::OnHit(const HitInfo& hitInfo)
{
	// ダメージが通らなかったら何もしない
	if (!health_.Damage(hitInfo.damage)) return false;

	// 当たった位置に火花を出す
	EffectManager::GetInstance()->Play(EFFECT_ID::PLAYER_HIT, hitInfo.hitPos);

	// 倒れたら、のけぞらない
	if (health_.IsDead()) return true;

	// 無敵
	health_.SetInvincible(HIT_INVINCIBLE_FRAME);
	
	// 吹き飛び
	if (hitInfo.reaction == HIT_REACTION::KNOCKBACK)
	{
		// ノックバック処理
		PrepareKnockback(hitInfo);
		state_.RequestState(PLAYER_STATE::KNOCKBACK);
		InputManager::GetInstance()->StartPadVibration(350, 250);

		return true;
	}

	// 怯み
	state_.RequestState(PLAYER_STATE::HIT);
	InputManager::GetInstance()->StartPadVibration(200, 150);

	return true;
}

bool Player::IsDead(void) const
{
	// 死亡ステートでなければ、終わっていない
	if (state_.GetStateId() != PLAYER_STATE::DEAD) return false;

	// アニメーションが最後まで再生したか
	return animationController_->IsEnd();
}

void Player::StartStanding(void)
{
	// 起き上がりアニメを再生
	AnimationController::PlayParam playParam;
	playParam.isLoop = false;
	playParam.blendFrame = STANDING_BLEND_FRAME;
	playParam.isForce = true;
	animationController_->Play(static_cast<int>(ANIM_TYPE::STANDING), playParam);
}

bool Player::IsDamaged(void) const
{
	PLAYER_STATE stateId = state_.GetStateId();

	if (stateId == PLAYER_STATE::HIT) return true;
	if (stateId == PLAYER_STATE::KNOCKBACK) return true;
	return stateId == PLAYER_STATE::DEAD;
}

void Player::ConsumeSprintStamina(void)
{
	staminaGauge_.Sub(SPRINT_STAMINA_PER_FRAME);
}

void Player::InitLoad(void)
{
	// モデルのロード
	ResourceManager::GetInstance()->Load(ResourceManager::SRC::PLAYER);

	// 剣のロード
	ResourceManager::GetInstance()->Load(ResourceManager::SRC::PLAYER_SWORD);

	// モデルアニメーションのロード
	ResourceManager::GetInstance()->Load(ResourceManager::SRC::PLAYER_ANIM_IDLE);
	ResourceManager::GetInstance()->Load(ResourceManager::SRC::PLAYER_ANIM_WALK);
	ResourceManager::GetInstance()->Load(ResourceManager::SRC::PLAYER_ANIM_RUN);
	ResourceManager::GetInstance()->Load(ResourceManager::SRC::PLAYER_ANIM_ATTACK_1);
	ResourceManager::GetInstance()->Load(ResourceManager::SRC::PLAYER_ANIM_ATTACK_2);
	ResourceManager::GetInstance()->Load(ResourceManager::SRC::PLAYER_ANIM_ATTACK_3);
	ResourceManager::GetInstance()->Load(ResourceManager::SRC::PLAYER_ANIM_ROLL);
	ResourceManager::GetInstance()->Load(ResourceManager::SRC::PLAYER_ANIM_HIT);
	ResourceManager::GetInstance()->Load(ResourceManager::SRC::PLAYER_ANIM_DEATH);
	ResourceManager::GetInstance()->Load(ResourceManager::SRC::PLAYER_ANIM_KNOCKBACK);
	ResourceManager::GetInstance()->Load(ResourceManager::SRC::PLAYER_ANIM_STANDING);
}

void Player::InitTransform(void)
{
	if (modelId_ == -1)
	{
		modelId_ = ResourceManager::GetInstance()->LoadModelDuplicate(
												ResourceManager::SRC::PLAYER);
	}

	// モデルの角度
	angle_ = { 0.0f, Math::Deg2Rad(INIT_ANGLE_DEG_Y), 0.0f };
	localAngle_ = { 0.0f, Math::Deg2Rad(DEFAULT_LOCAL_ANGLE_DEG_Y), 0.0f };

	// 角度から方向に変換する
	moveDir_ = { sinf(angle_.y), 0.0f, cosf(angle_.y) };
	preInputDir_ = moveDir_;

	// 行列の合成(子, 親と指定すると親⇒子の順に適用される)
	MATRIX mat = Matrix::Multiplication(localAngle_, angle_);

	// 回転行列をモデルに反映
	MV1SetRotationMatrix(modelId_, mat);

	// モデルの位置設定
	pos_ = INIT_POS;
	MV1SetPosition(modelId_, pos_);
}

void Player::InitCollider(void)
{
	// 足元の線分(地面判定)
	groundLine_ = new ColliderLine(
		ColliderBase::TAG::PLAYER, &pos_, LINE_START_POS, LINE_END_POS);

	// 体のカプセル(壁判定)
	bodyCapsule_ = new ColliderCapsule(
		ColliderBase::TAG::PLAYER, &pos_, START_CAPSULE_POS, END_CAPSULE_POS, CAPSULE_RADIUS);

	// 食らい判定
	hurtbox_ = std::make_unique<PlayerHurtbox>(modelId_, this);
}

void Player::InitAnimation(void)
{
	// モデルアニメーション制御の初期化
	animationController_ = new AnimationController(modelId_);

	// モデルアニメーションの追加
	AddAnimation(ANIM_TYPE::IDLE, ResourceManager::SRC::PLAYER_ANIM_IDLE, ANIMATION_SPEED);
	AddAnimation(ANIM_TYPE::RUN, ResourceManager::SRC::PLAYER_ANIM_RUN, ANIMATION_SPEED);
	AddAnimation(ANIM_TYPE::SPRINT, ResourceManager::SRC::PLAYER_ANIM_RUN, STANDING_ANIMATION_SPEED);
	AddAnimation(ANIM_TYPE::ATTACK_1, ResourceManager::SRC::PLAYER_ANIM_ATTACK_1, ATTACK_ANIMATION_SPEED);
	AddAnimation(ANIM_TYPE::ATTACK_2, ResourceManager::SRC::PLAYER_ANIM_ATTACK_2, ATTACK_ANIMATION_SPEED);
	AddAnimation(ANIM_TYPE::ATTACK_3, ResourceManager::SRC::PLAYER_ANIM_ATTACK_3, ATTACK_ANIMATION_SPEED);
	AddAnimation(ANIM_TYPE::ROLL, ResourceManager::SRC::PLAYER_ANIM_ROLL, ROLL_ANIMATION_SPEED);
	AddAnimation(ANIM_TYPE::HIT, ResourceManager::SRC::PLAYER_ANIM_HIT, HIT_ANIMATION_SPEED);
	AddAnimation(ANIM_TYPE::DEAD, ResourceManager::SRC::PLAYER_ANIM_DEATH, ANIMATION_SPEED);
	AddAnimation(ANIM_TYPE::KNOCKBACK, ResourceManager::SRC::PLAYER_ANIM_KNOCKBACK, KNOCKBACK_ANIMATION_SPEED);
	AddAnimation(ANIM_TYPE::STANDING, ResourceManager::SRC::PLAYER_ANIM_STANDING, STANDING_ANIMATION_SPEED);

	animationController_->SetRootFrame(MV1SearchFrame(modelId_, ROOT_FRAME_NAME));

	// 回避アニメの腰のずれを打ち消す
	animationController_->SetCancelRootMove(static_cast<int>(ANIM_TYPE::ROLL));
	
	// ノックバックアニメの腰のずれを打ち消す
	animationController_->SetCancelRootMove(static_cast<int>(ANIM_TYPE::KNOCKBACK));

	// 起き上がりアニメの腰のずれを打ち消す
	animationController_->SetCancelRootMove(static_cast<int>(ANIM_TYPE::STANDING));

	// 攻撃の移動を打ち消す
	animationController_->SetCancelRootMove(static_cast<int>(ANIM_TYPE::ATTACK_1));
	animationController_->SetCancelRootMove(static_cast<int>(ANIM_TYPE::ATTACK_2));
	animationController_->SetCancelRootMove(static_cast<int>(ANIM_TYPE::ATTACK_3));
}

void Player::InitPost(void)
{
	// スキンメッシュ用のシェーダーを準備
	InitSkinMeshShader();

	// ステートの追加
	state_.Register(PLAYER_STATE::IDLE, std::make_unique<PlayerIdleState>());
	state_.Register(PLAYER_STATE::MOVE, std::make_unique<PlayerMoveState>());
	state_.Register(PLAYER_STATE::ATTACK, std::make_unique<PlayerAttackState>());
	state_.Register(PLAYER_STATE::DEAD, std::make_unique<PlayerDeadState>());
	state_.Register(PLAYER_STATE::DODGE, std::make_unique<PlayerDodgeState>());
	state_.Register(PLAYER_STATE::HIT, std::make_unique<PlayerHitState>());
	state_.Register(PLAYER_STATE::KNOCKBACK, std::make_unique<PlayerKnockbackState>());

	state_.Start(PLAYER_STATE::IDLE);

	// HP を満タンにして、0 になったときの通知先を登録する
	health_.Init(MAX_HP);
	health_.SetOnDead([this]() { OnDead(); });

	// スタミナは満タンから始めて、使うのをやめると少し待ってから回復する
	GaugeParam staminaParam;
	staminaParam.initValue = MAX_STAMINA;
	staminaParam.max = MAX_STAMINA;
	staminaParam.changePerFrame = STAMINA_RECOVER_PER_FRAME;
	staminaParam.waitFrameMax = STAMINA_RECOVER_WAIT_FRAME;
	staminaGauge_.Init(staminaParam);

	// 使い切ったら疲れた状態にする
	staminaGauge_.SetOnEmpty([this]() { isExhausted_ = true; });

	isExhausted_ = false;

	// 攻撃パラメータの設定
	InitAttackParam();

	// 剣を右手に持たせる
	weapon_.Init(modelId_, HAND_FRAME_NAME);
}

void Player::OnDead(void)
{
	// 死亡は外部から切り替えを依頼
	state_.RequestState(PLAYER_STATE::DEAD);
}

void Player::UpdateStamina(void)
{
	// 自動回復
	staminaGauge_.Update();

	// 疲れていなければ、何もしない
	if (!isExhausted_) return;

	// ある程度回復したら、疲れた状態から戻る
	if (staminaGauge_.GetRate() < EXHAUSTED_RECOVER_RATE) return;

	isExhausted_ = false;
}

void Player::InitAttackParam(void)
{
	AttackParam& slash1 = attackParams_[static_cast<int>(PLAYER_ATTACK_ID::SLASH_1)];
	slash1.damage = 30;
	slash1.animType = static_cast<int>(ANIM_TYPE::ATTACK_1);

	// 剣のカプセル
	AttackHitVolume swordVolume;
	swordVolume.radius = SWORD_RADIUS;
	swordVolume.activeStart = 18.0f;
	swordVolume.activeEnd = 25.0f;
	slash1.hitVolumes.push_back(swordVolume);

	AttackParam& slash2 = attackParams_[static_cast<int>(PLAYER_ATTACK_ID::SLASH_2)];
	slash2.damage = 35;
	slash2.animType = static_cast<int>(ANIM_TYPE::ATTACK_2);

	// 剣のカプセル（判定の区間は、Attack2 のアニメに合わせて調整する）
	AttackHitVolume swordVolume2;
	swordVolume2.radius = SWORD_RADIUS;
	swordVolume2.activeStart = 23.0f;
	swordVolume2.activeEnd = 26.0f;
	slash2.hitVolumes.push_back(swordVolume2);

	AttackParam& slash3 = attackParams_[static_cast<int>(PLAYER_ATTACK_ID::SLASH_3)];
	slash3.damage = 45;
	slash3.animType = static_cast<int>(ANIM_TYPE::ATTACK_3);

	// 剣のカプセル（判定の区間は、Attack3 のアニメに合わせて調整する）
	AttackHitVolume swordVolume3;
	swordVolume3.radius = SWORD_RADIUS;
	swordVolume3.activeStart = 40.0f;
	swordVolume3.activeEnd = 45.0f;
	slash3.hitVolumes.push_back(swordVolume3);
}

VECTOR Player::CalcInputDir(void) const
{
	VECTOR dir = Math::VECTOR_ZERO;

	if (InputManager::GetInstance()->IsAction(INPUT_INFO::ACTION::MOVE_UP)) { dir = VAdd(dir, Math::DIR_F); }
	if (InputManager::GetInstance()->IsAction(INPUT_INFO::ACTION::MOVE_LEFT)) { dir = VAdd(dir, Math::DIR_L); }
	if (InputManager::GetInstance()->IsAction(INPUT_INFO::ACTION::MOVE_DOWN)) { dir = VAdd(dir, Math::DIR_B); }
	if (InputManager::GetInstance()->IsAction(INPUT_INFO::ACTION::MOVE_RIGHT)) { dir = VAdd(dir, Math::DIR_R); }

	return dir;
}

VECTOR Player::ToWorldDir(const VECTOR& localDir) const
{
	// カメラの Y 回転だけを使う
	VECTOR cameraAngles = camera_->GetAngle();
	MATRIX mat = MGetRotY(cameraAngles.y);

	return VTransform(VNorm(localDir), mat);
}

void Player::FaceInputDir(void)
{
	VECTOR dir = CalcInputDir();

	// 向きがなければ、今の向きのまま
	if (Math::EqualsVZero(dir)) return;

	// 移動の補間の基準もそろえておく
	preInputDir_ = VNorm(dir);

	// 向きを即座に変える
	moveDir_ = ToWorldDir(dir);
	angle_.y = atan2f(moveDir_.x, moveDir_.z);
}

void Player::PrepareKnockback(const HitInfo& hitInfo)
{
	// 攻撃した側から自分へ向かう向き
	VECTOR awayDir = VSub(pos_, hitInfo.attackerPos);
	awayDir.y = 0.0f;

	// 同じ位置なら、今の向きの後ろへ飛ばす
	if (Math::EqualsVZero(awayDir))
	{
		awayDir = VScale(GetForward(), -1.0f);
	}
	awayDir = VNorm(awayDir);

	// 横に吹き飛ばす向き
	VECTOR sideDir = CalcKnockbackSideDir(hitInfo);

	// 離れる向きに横向きを混ぜる
	VECTOR mixedDir = VAdd(awayDir, VScale(sideDir, hitInfo.knockbackSideRate));

	knockbackDir_ = VNorm(mixedDir);
	knockbackSpeed_ = hitInfo.knockbackSpeed;
}

VECTOR Player::CalcKnockbackSideDir(const HitInfo& hitInfo) const
{
	// 攻撃した側の右方向
	VECTOR attackerRight = { hitInfo.attackerForward.z, 0.0f, -hitInfo.attackerForward.x };

	// 攻撃で横の向きが決まっていれば、その向きへ飛ばす
	if (hitInfo.knockbackSide == KNOCKBACK_SIDE::RIGHT) return attackerRight;
	if (hitInfo.knockbackSide == KNOCKBACK_SIDE::LEFT) return VScale(attackerRight, -1.0f);

	// 攻撃した側から自分への向き
	VECTOR toSelf = VSub(pos_, hitInfo.attackerPos);

	// 右側にいれば右へ、左側にいれば左へ飛ばす
	if (VDot(toSelf, attackerRight) >= 0.0f) return attackerRight;

	return VScale(attackerRight, -1.0f);
}

void Player::StartAttack(PLAYER_ATTACK_ID id, bool isCombo)
{
	const AttackParam& param = attackParams_[static_cast<int>(id)];

	// 入力があれば、その方向へすぐ向く
	FaceInputDir();

	// 攻撃アニメーションを再生
	AnimationController::PlayParam playParam;
	playParam.isLoop = false;
	playParam.blendFrame = isCombo ? COMBO_BLEND_FRAME : ATTACK_BLEND_FRAME;
	playParam.isForce = true;
	animationController_->Play(param.animType, playParam);

	// 判定の準備
	attackController_.Start(param);
}

void Player::EndAttack(void)
{
	attackController_.Stop();
}

void Player::OnAttackHit(void)
{
	attackController_.NotifyHit();
}

void Player::StartDodge(int invincibleFrame)
{
	AudioManager::GetInstance()->PlaySE(SOUND_ID::SE_PLAYER_DODGE);

	animationController_->Play(static_cast<int>(ANIM_TYPE::ROLL), false);

	// 入力があれば、その方向へすぐ向く
	FaceInputDir();

	// 前半だけ無敵
	health_.SetInvincible(invincibleFrame);

	// 回避でスタミナを使う
	staminaGauge_.Sub(DODGE_STAMINA_COST);
}

const Hurtbox* Player::GetHurtbox(void) const
{
	return hurtbox_.get();
}

void Player::StartHit(void)
{
	// のけぞりアニメーションを再生
	AnimationController::PlayParam playParam;
	playParam.isLoop = false;
	playParam.blendFrame = HIT_BLEND_FRAME;
	playParam.isForce = true;
	animationController_->Play(static_cast<int>(ANIM_TYPE::HIT), playParam);

	AudioManager::GetInstance()->PlaySE(SOUND_ID::SE_PLAYER_DAMAGE);
}

void Player::ExtendInvincible(int frame)
{
	health_.SetInvincible(frame);
}

void Player::StartKnockback(void)
{
	// 攻撃した側を向く
	VECTOR faceDir = VScale(knockbackDir_, -1.0f);
	angle_.y = atan2f(faceDir.x, faceDir.z);

	moveDir_ = faceDir;

	AnimationController::PlayParam playParam;
	playParam.isLoop = false;
	playParam.blendFrame = HIT_BLEND_FRAME;
	playParam.isForce = true;
	animationController_->Play(static_cast<int>(ANIM_TYPE::KNOCKBACK), playParam);

	AudioManager::GetInstance()->PlaySE(SOUND_ID::SE_PLAYER_DAMAGE);
}

void Player::UpdateKnockbackMove(float decayRate)
{
	// 吹き飛ぶ向きへ進む
	pos_ = VAdd(pos_, VScale(knockbackDir_, knockbackSpeed_));

	// 少しずつ遅くする
	knockbackSpeed_ *= decayRate;
}