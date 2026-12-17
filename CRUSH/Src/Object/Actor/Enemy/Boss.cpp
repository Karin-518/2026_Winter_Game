#include <memory>
#include <cmath>
#include <limits>
#include <algorithm>
#include "../../../Audio/AudioManager.h"
#include "../../../Resource/ResourceManager.h"
#include "../../../Effect/EffectManager.h"
#include "../../../Common/Math/Math.h"
#include "../../../Common/Math/MatrixUtility.h"
#include "../../../UI/DamageNumber/DamageNumberManager.h"
#include "../../Common/AnimationController/AnimationController.h"
#include "../../Common/Attack/HitInfo.h"
#include "../../Common/HitStop/HitStop.h"
#include "../../Common/CameraShake/CameraShake.h"
#include "../../Collider/Line/ColliderLine.h"
#include "../../Collider/Capsule/ColliderCapsule.h"
#include "../Player/Player.h"
#include "State/BossIdleState.h"
#include "State/BossAttackState.h"
#include "State/BossDeadState.h"
#include "State/BossTurnState.h"
#include "State/BossFlinchState.h"
#include "State/BossRoarState.h"
#include "Action/BossBiteAction.h"
#include "Action/BossRushAction.h"
#include "Action/BossTailSwipeAction.h"
#include "Action/BossFireballAction.h"
#include "Action/BossFlyFireAction.h"
#include "Action/BossLeapBiteAction.h"

#include "Boss.h"

namespace
{
	// 足元の線分の始点
	constexpr VECTOR LINE_START_POS = { 0.0f, 10.0f, 0.0f };

	// 足元の線分の終点
	constexpr VECTOR LINE_END_POS = { 0.0f, -10.0f, 0.0f };

	// 当たり判定のカプセルの開始位置
	constexpr VECTOR START_CAPSULE_POS = { 0.0f, 250.0f, 0.0f };

	// 当たり判定のカプセルの終了位置
	constexpr VECTOR END_CAPSULE_POS = { 0.0f, 120.0f, 0.0f };

	// 当たり判定のカプセルの半径
	constexpr float CAPSULE_RADIUS = 120.0f;

	// ボスの最大HP
	constexpr int MAX_HP = 1500;

	// アニメーション速度
	constexpr float ANIMATION_SPEED = 0.5f;

	// 旋回アニメーション速度
	constexpr float TURN_ANIMATION_SPEED = 0.7f;

	// 初期位置
	constexpr VECTOR INIT_POS = { -138.0f, 0.0f, -830.0f };

	// 初期の向き
	constexpr float INIT_ANGLE_DEG_Y = 255.0f;

	constexpr BossPartParam PART_PARAMS[] =
	{
		{ BOSS_PART::HEAD, "Tongue_3", "Neck_3", 90.0f, 60.0f },
		{ BOSS_PART::BODY, "Chest", "Tail_01", 120.0f, 120.0f },
		{ BOSS_PART::LEFT_THIGH, "Leg_L", "Knee_L", 50.0f, 80.0f },
		{ BOSS_PART::RIGHT_THIGH, "Leg_R", "Knee_R", 50.0f, 80.0f },
		{ BOSS_PART::TAIL, "Hip", "Tail_09", 40.0f, 80.0f },
	};

	// 押し出し用のカプセル
	constexpr PushboxParam PUSHBOX_PARAMS[] =
	{
		{ "Chest", "Tail_01", 110.0f },		// 胴
		{ "Leg_L", "Knee_L", 50.0f },		// 左脚
		{ "Leg_R", "Knee_R", 50.0f },		// 右脚
	};

	// 近距離とみなす半径
	constexpr float NEAR_RADIUS = 500.0f;

	// 長距離とみなす半径
	constexpr float FAR_RADIUS = 3000.0f;

	// 正面とみなす角度
	constexpr float FRONT_ANGLE_DEG = 35.0f;

	// 後ろとみなす角度
	constexpr float BACK_ANGLE_DEG = 135.0f;

	// 火の玉を出す口のフレーム名
	constexpr const char* MOUTH_FRAME_NAME = "Jaw";

	// 口の炎を出す、口の両端の位置
	// 左右で X の符号だけ逆にしている
	const VECTOR MOUTH_FIRE_LOCAL_OFFSETS[] =
	{
		{ 25.0f, 0.0f, 10.0f },		// 片側の口の端
		{ -25.0f, 0.0f, 10.0f },	// 反対側の口の端
	};

	// 口の炎の位置を確かめる球の半径
	constexpr float MOUTH_FIRE_DEBUG_RADIUS = 8.0f;

	// 火の玉が狙う高さ
	constexpr float FIREBALL_AIM_HEIGHT = 100.0f;

	// ヒットストップのフレーム数
	constexpr int HIT_STOP_FRAME = 5;

	// 怯みゲージの最大値
	constexpr float FLINCH_GAUGE_MAX = 100.0f;

	// 怯みゲージが自然に減る量
	constexpr float FLINCH_DECAY_PER_FRAME = -0.05f;

	// 最後に当ててから、怯みゲージが減り始めるまでのフレーム数（3秒）
	constexpr int FLINCH_DECAY_WAIT = 180;

	// 傷口に当てたときのダメージ倍率
	constexpr float WOUND_DAMAGE_RATE = 1.5f;

	// 怒りゲージの最大値
	constexpr float RAGE_GAUGE_MAX = 300.0f;

	// 怒りが続くフレーム数
	constexpr int RAGE_DURATION_FRAME = 60 * 30;

	// 怒り中の溜めの速さの倍率
	constexpr float RAGE_WINDUP_SPEED_RATE = 1.5f;

	// 怒り中の怯みゲージの溜まりやすさ
	constexpr float RAGE_FLINCH_RATE = 1.0f;

	// 怒り中の体の色
	constexpr COLOR_F RAGE_BODY_COLOR = { 1.0f, 0.6f, 0.6f, 1.0f };

	// 体の色が変わりきるまでのフレーム数
	constexpr float RAGE_TINT_FRAME = 30.0f;

	// 怒り中の1回目の攻撃の隙の長さの倍率
	constexpr float RAGE_CHAIN_RECOVERY_RATE = 0.25f;
}

Boss::Boss(Player* player, HitStop* hitStop, CameraShake* shake, DamageNumberManager* damage)
	:
	player_(player),
	hitStop_(hitStop),
	cameraShake_(shake),
	damageNumbers_(damage),
	health_(),
	state_(*this),
	attackController_(),
	attackParams_(),
	attackSelector_(),
	nextAttackId_(BOSS_ATTACK_ID::NONE),
	flinchGauge_(),
	rageGauge_(),
	isRage_(false),
	isRoarPending_(false),
	rageFrame_(0),
	isChainAttack_(false),
	isSkipIdleWait_(false),
	rageTintRate_(0.0f),
	fireballs_(),
	targetSide_(TARGET_SIDE::NONE),
	mouthFrameIndex_(-1),
	mouthFireHandles_{ -1, -1 }
{
}

Boss::~Boss(void)
{
}

void Boss::Update(void)
{
	if (hitStop_->IsStopping()) return;

	// ステートの更新
	state_.Update();

	flinchGauge_.Update();

	// 怒りの残り時間
	UpdateRage();

	// アニメ・回転・位置の更新
	ActorBase::Update();

	for (auto& part : parts_)
	{
		part->Update();
	}

	for (auto& pushbox : pushboxes_)
	{
		pushbox->Update();
	}

	// 攻撃のボーンの位置をとる
	UpdateAttackCapsules();

	// 重みの回復
	attackSelector_.Update();

	// 火の玉の更新
	UpdateFireballs();

	// 口の炎を口に合わせる
	UpdateMouthFire();

	// 攻撃の更新
	attackController_.Update(*animationController_);

	// 判定が出始めた瞬間に、攻撃本体の音を鳴らす
	if (attackController_.IsActiveStarted() && nextAttackId_ != BOSS_ATTACK_ID::NONE)
	{
		AudioManager::GetInstance()->PlaySE(GetCurrentAction()->GetAttackSoundID());
	}
}

void Boss::Draw(void)
{
	// 怒りの度合いに合わせて、元の色（白）と怒りの色の間をとる
	COLOR_F bodyColor = GetColorF(
		1.0f + (RAGE_BODY_COLOR.r - 1.0f) * rageTintRate_,
		1.0f + (RAGE_BODY_COLOR.g - 1.0f) * rageTintRate_,
		1.0f + (RAGE_BODY_COLOR.b - 1.0f) * rageTintRate_,
		1.0f);
	MV1SetDifColorScale(modelId_, bodyColor);

	ActorBase::Draw();

	// 火の玉の描画
	for (const auto& fireball : fireballs_)
	{
		fireball->Draw();
	}

#ifdef _DEBUG
	// デバッグ表示
	DrawFormatString(0, 130, 0xffffff, "ボスHP：%d / %d", health_.GetHp(), health_.GetMaxHp());

	attackController_.DrawDebug();

	for (const auto& part : parts_)
	{
		part->DrawDebug();
		part->DrawWoundDebug();
	}

	for (const auto& pushbox : pushboxes_)
	{
		pushbox->DrawDebug();
	}

	attackSelector_.DrawDebug();

	DrawSphere3D(pos_, NEAR_RADIUS, 8, 0xff0000, 0xff0000, false);
	DrawSphere3D(pos_, FAR_RADIUS, 8, 0x00ff00, 0x00ff00, false);

	// 口の炎を出す位置（口の両端）
	if (mouthFrameIndex_ != -1)
	{
		for (int i = 0; i < MOUTH_FIRE_NUM; i++)
		{
			DrawSphere3D(CalcMouthFirePos(i), MOUTH_FIRE_DEBUG_RADIUS, 8, 0xffff00, 0xffff00, true);
		}
	}

	// 弧を何本の線に分けて描くか
	constexpr int FRONT_FAN_DIVISION = 16;

	// 扇の中心（地面に埋まらないよう、ボスの足元を少し浮かせる）
	VECTOR fanCenterPos = VAdd(pos_, VGet(0.0f, 5.0f, 0.0f));

	// ボスが今向いている向き（高さは無視する）
	VECTOR fanForward = moveDir_;
	fanForward.y = 0.0f;
	fanForward = VNorm(fanForward);

	// 中心線から片側の角度
	float frontHalfRad = Math::Deg2Rad(FRONT_ANGLE_DEG);

	// プレイヤーが今正面にいれば赤、いなければ緑
	unsigned int frontColor = 0x00ff00;
	if (CalcSideToPlayer() == TARGET_SIDE::FRONT)
	{
		frontColor = 0xff0000;
	}

	// 真正面の線（黄色）
	DrawLine3D(fanCenterPos, VAdd(fanCenterPos, VScale(fanForward, NEAR_RADIUS)), 0xffff00);

	// 扇の片方の端（ここから弧を描き始める）
	VECTOR edgeDir = VTransform(fanForward, MGetRotY(-frontHalfRad));
	VECTOR prevArcPos = VAdd(fanCenterPos, VScale(edgeDir, NEAR_RADIUS));
	DrawLine3D(fanCenterPos, prevArcPos, frontColor);

	// 弧を細かい線でつないで描く
	float arcStepRad = (frontHalfRad * 2.0f) / FRONT_FAN_DIVISION;
	for (int arcIndex = 1; arcIndex <= FRONT_FAN_DIVISION; arcIndex++)
	{
		float arcAngleRad = -frontHalfRad + arcStepRad * arcIndex;
		VECTOR arcDir = VTransform(fanForward, MGetRotY(arcAngleRad));
		VECTOR arcPos = VAdd(fanCenterPos, VScale(arcDir, NEAR_RADIUS));
		DrawLine3D(prevArcPos, arcPos, frontColor);
		prevArcPos = arcPos;
	}

	// もう片方の端（最後の弧の点が、もう片方の端になる）
	DrawLine3D(fanCenterPos, prevArcPos, frontColor);

	DrawFormatString(0, 150, 0xffffff, "怯み：%.0f / %.0f",
		flinchGauge_.GetValue(), flinchGauge_.GetMax());

	// 怒り中は残り秒数と、続けての攻撃の何回目かを出す
	if (isRage_)
	{
		DrawFormatString(0, 170, 0xff4040, "怒り中：残り%.1f秒 %s",
			rageFrame_ / 60.0f, isChainAttack_ ? "（2回目）" : "（1回目）");
	}
	else
	{
		DrawFormatString(0, 170, 0xffffff, "怒り：%.0f / %.0f",
			rageGauge_.GetValue(), rageGauge_.GetMax());
	}

	int y = 330;
	for (const auto& part : parts_)
	{
		const Gauge& g = part->GetWoundGauge();
		DrawFormatString(0, y, part->IsWound() ? 0xff4040 : 0xffffff,
			"部位%d 傷：%.0f / %.0f%s", static_cast<int>(part->GetPart()),
			g.GetValue(), g.GetMax(), part->IsWound() ? " [傷口]" : "");
		y += 20;
	}

#endif //_DEBUG
}

bool Boss::OnHit(const HitInfo& hitInfo)
{
	// 当たった部位
	ColliderPart* part = FindPart(hitInfo.hurtbox);

	// 傷口に当たったら、ダメージを上げる
	// （この攻撃で傷口になった場合は上げない。ゲージ処理より先に見る）
	int damage = hitInfo.damage;

	// 傷口に当たったか
	bool isWoundHit = false;

	if (part != nullptr && part->IsWound())
	{
		damage = static_cast<int>(std::round(damage * WOUND_DAMAGE_RATE));
		isWoundHit = true;
	}

	// ダメージが通らなければ、何もしない
	bool isDamaged = health_.Damage(damage);
	if (!isDamaged) return false;

	// ダメージの数字を出す
	if (damageNumbers_ != nullptr)
	{
		damageNumbers_ ->Spawn(hitInfo.hitPos, damage, isWoundHit);
	}

	// 死んでいなければ、ゲージ処理
	if (!health_.IsDead())
	{
		// 怒りゲージは、受けたダメージで溜める
		// 怯みより先に溜める
		AddRageDamage(static_cast<float>(damage));

		// 部位のゲージは今までどおり、上げる前のダメージで調整する
		AddPartDamage(part, static_cast<float>(hitInfo.damage), hitInfo.hitPos);
	}

	// 当たった位置に火花を出す
	EffectManager::GetInstance()->Play(EFFECT_ID::HIT_SPARK, hitInfo.hitPos);
	
	// SEを再生
	AudioManager::GetInstance()->PlaySE(SOUND_ID::SE_PLAYER_SWING_1);
	
	// ヒットストップ
	hitStop_->Start(HIT_STOP_FRAME);

	return true;
}

bool Boss::IsDead(void) const
{
	// 死亡ステートでなければ、終わっていない
	if (state_.GetStateId() != BOSS_STATE::DEAD) return false;

	// アニメーションが最後まで再生したか
	return animationController_->IsEnd();
}

void Boss::StartAttack(void)
{
	// 攻撃が選ばれていなければ何もしない
	if (nextAttackId_ == BOSS_ATTACK_ID::NONE) return;

	// 少しずれていても、攻撃の最初にプレイヤーの方へ向き直る
	FacePlayer();

	// 使う攻撃のデータ
	const AttackParam& param = attackParams_[static_cast<int>(nextAttackId_)];

	int windupAnim = param.animType;
	if (param.windupAnimType != NO_ANIM)
	{
		windupAnim = param.windupAnimType;
	}

	// 攻撃アニメーションを再生
	AnimationController::PlayParam playParam;
	playParam.isLoop = false;
	playParam.blendFrame = 10;
	playParam.isForce = true;
	animationController_->Play(windupAnim, playParam);

	attackController_.Start(param);
}

void Boss::EndAttack(void)
{
	attackController_.Stop();

	// 撃つ前にひるみ等で攻撃が終わったときも、口の炎を残さない
	StopMouthFire();
}

void Boss::OnAttackHit(void)
{
	attackController_.NotifyHit();
}

std::vector<const Hurtbox*> Boss::GetHurtboxes(void) const
{
	std::vector<const Hurtbox*> hurtboxes;

	for (const auto& part : parts_)
	{
		hurtboxes.push_back(part.get());
	}

	return hurtboxes;
}

std::vector<const Pushbox*> Boss::GetPushboxes(void) const
{
	std::vector<const Pushbox*> pushboxes;

	for (const auto& pushbox : pushboxes_)
	{
		pushboxes.push_back(pushbox.get());
	}

	return pushboxes;
}

bool Boss::SelectAttack(void)
{
	// 距離を測る
	float distance = CalcDistanceToPlayer();

	// プレイヤーがどちら側にいるか
	targetSide_ = CalcSideToPlayer();

	// 攻撃を選択
	nextAttackId_ = attackSelector_.Select(distance);

	// 攻撃を選べたか
	if (nextAttackId_ != BOSS_ATTACK_ID::NONE) return true;

	return false;
}

void Boss::SetAttackActive(bool isActive)
{
	attackController_.SetActive(isActive);
}

float Boss::CalcTurnRadToPlayer(void) const
{
	// プレイヤーがいなければ回さない
	if (player_ == nullptr) return 0.0f;

	// ボスからプレイヤーへのベクトル
	VECTOR toPlayerVec = VSub(player_->GetPos(), pos_);
	toPlayerVec.y = 0.0f;

	// 同じ位置にいたら回さない
	if (Math::EqualsVZero(toPlayerVec)) return 0.0f;

	// ボスが今向いている向き
	VECTOR bossForward = moveDir_;
	bossForward.y = 0.0f;

	// 向きが出せないなら回さない
	if (Math::EqualsVZero(bossForward)) return 0.0f;

	// 正面の角度とプレイヤーがいる方向の角度
	float forwardRad = atan2f(bossForward.x, bossForward.z);
	float toPlayerRad = atan2f(toPlayerVec.x, toPlayerVec.z);

	// 差を -πからπの範囲にそろえる
	return Math::NormalizeAngle(toPlayerRad - forwardRad);
}

float Boss::GetAnimTurnRad(void) const
{
	return animationController_->GetRootYaw(CalcRootParentMatrix());
}

void Boss::SnapAngleToMoveDir(void)
{
	angle_.y = atan2f(moveDir_.x, moveDir_.z);
}

ColliderPart* Boss::FindPart(const Hurtbox* hurtbox)
{
	for (const auto& part : parts_)
	{
		if (part.get() == hurtbox) return part.get();
	}
	return nullptr;
}

void Boss::AddPartDamage(ColliderPart* part, float damage, const VECTOR& hitPos)
{
	if (part == nullptr) return;

	// 怯み中は、どちらのゲージも溜めない
	if (state_.GetStateId() == BOSS_STATE::FLINCH) return;

	// 傷口なら怯みゲージ、そうでなければ傷口ゲージ
	if (part->IsWound())
	{
		// 空中ブレス中は怯まない（空中で地上の怯みアニメにならないように）
		bool isFlyFire = state_.GetStateId() == BOSS_STATE::ATTACK
			&& nextAttackId_ == BOSS_ATTACK_ID::FLY_FIRE;
		if (isFlyFire) return;

		// 怒り中は遅めに溜まる
		float flinchDamage = damage;
		if (isRage_)
		{
			flinchDamage *= RAGE_FLINCH_RATE;
		}

		flinchGauge_.Add(flinchDamage);
		return;
	}

	part->AddWoundDamage(damage, hitPos);
}

void Boss::EndFlinch(void)
{
	// 怯みゲージを空にする
	flinchGauge_.Sub(flinchGauge_.GetMax());

	// 傷口を全部閉じて、また傷を作るところから始める
	for (auto& part : parts_)
	{
		if (part->IsWound()) part->CloseWound();
	}
}

int Boss::GetWindupFrame(void) const
{
	int windupFrame = GetCurrentAttackParam().windupFrame;
	if (!isRage_) return windupFrame;

	// アニメを速くした分だけ、溜めのフレームを短くする（同じところまで再生される）
	return static_cast<int>(std::ceil(windupFrame / RAGE_WINDUP_SPEED_RATE));
}

float Boss::GetWindupAnimRate(void) const
{
	float windupAnimRate = GetCurrentAttackParam().windupAnimRate;
	if (!isRage_) return windupAnimRate;

	return windupAnimRate * RAGE_WINDUP_SPEED_RATE;
}

int Boss::GetRecoveryFrame(void) const
{
	const AttackParam& param = GetCurrentAttackParam();

	// 怒り中の1回目でなければ、元の隙のまま
	if (!isRage_ || isChainAttack_) return param.recoveryFrame;

	// 隙専用のアニメ（空中ブレスの着地など）は、途中で切ると不自然なので縮めない
	if (param.recoveryAnimType != NO_ANIM) return param.recoveryFrame;

	// すぐ2回目を出して、続けて攻撃しているように見せる
	return static_cast<int>(std::ceil(param.recoveryFrame * RAGE_CHAIN_RECOVERY_RATE));
}

void Boss::OnAttackFinished(void)
{
	// 怒り中の1回目なら、待機の待ち時間を飛ばして、選び直した攻撃をすぐ出す
	if (isRage_ && !isChainAttack_)
	{
		isChainAttack_ = true;
		isSkipIdleWait_ = true;
		return;
	}

	// 2回目が終わった、または怒っていない
	isChainAttack_ = false;
}

bool Boss::ConsumeSkipIdleWait(void)
{
	bool isSkip = isSkipIdleWait_;
	isSkipIdleWait_ = false;
	return isSkip;
}

void Boss::AddRageDamage(float damage)
{
	// 怒り中・吠える予定のとき・怯み中は溜めない
	if (isRage_) return;
	if (isRoarPending_) return;
	if (state_.GetStateId() == BOSS_STATE::FLINCH) return;

	rageGauge_.Add(damage);
}

void Boss::UpdateRage(void)
{
	// 体の色を、怒り中は赤へ、そうでなければ元の色へ少しずつ近づける
	float tintStep = 1.0f / RAGE_TINT_FRAME;
	if (isRage_)
	{
		rageTintRate_ = (std::min)(rageTintRate_ + tintStep, 1.0f);
	}
	else
	{
		rageTintRate_ = (std::max)(rageTintRate_ - tintStep, 0.0f);
	}

	if (!isRage_) return;

	rageFrame_--;

	// 時間切れで解除
	if (rageFrame_ <= 0) EndRage();
}

void Boss::StartRage(void)
{
	isRage_ = true;
	rageFrame_ = RAGE_DURATION_FRAME;

	// 次の怒りはまた0から溜める
	rageGauge_.Sub(rageGauge_.GetMax());

	// 怒ったことをプレイヤーに知らせる
	AudioManager::GetInstance()->PlaySE(SOUND_ID::SE_BOSS_ROAR);
}

void Boss::EndRage(void)
{
	isRage_ = false;
	rageFrame_ = 0;

	// 続けての攻撃も取りやめる
	isChainAttack_ = false;
	isSkipIdleWait_ = false;
}

void Boss::InitLoad(void)
{
	ResourceManager::GetInstance()->Load(ResourceManager::SRC::BOSS);
}

void Boss::InitTransform(void)
{
	if (modelId_ == -1)
	{
		modelId_ = ResourceManager::GetInstance()->LoadModelDuplicate(
			ResourceManager::SRC::BOSS);
	}

	// モデルの角度
	angle_ = { 0.0f, Math::Deg2Rad(INIT_ANGLE_DEG_Y), 0.0f };
	localAngle_ = { 0.0f, Math::Deg2Rad(180.0f), 0.0f };

	// 角度から方向に変換する
	moveDir_ = { sinf(angle_.y), 0.0f, cosf(angle_.y) };

	// 行列の合成(子, 親と指定すると親⇒子の順に適用される)
	MATRIX mat = Matrix::Multiplication(localAngle_, angle_);

	// 回転行列をモデルに反映
	MV1SetRotationMatrix(modelId_, mat);

	// モデルの位置設定
	pos_ = INIT_POS;
	MV1SetPosition(modelId_, pos_);

	MV1SetScale(modelId_, VGet(1.5f, 1.5f, 1.5f));
}

void Boss::InitCollider(void)
{
	// 足元の線分(地面判定)
	groundLine_ = new ColliderLine(
		ColliderBase::TAG::ENEMY, &pos_, LINE_START_POS, LINE_END_POS);

	// 体のカプセル(壁判定)
	bodyCapsule_ = new ColliderCapsule(
		ColliderBase::TAG::ENEMY, &pos_, START_CAPSULE_POS, END_CAPSULE_POS, CAPSULE_RADIUS);

	// 部位ごとの当たり判定
	InitParts();

	// 押し出し用のカプセル
	InitPushboxes();
}

void Boss::InitAnimation(void)
{
	// モデルアニメーション制御の初期化
	animationController_ = new AnimationController(modelId_);

	AddAnimation(ANIM_TYPE::BITE, ResourceManager::SRC::BOSS_ANIM_BITE_1, ANIMATION_SPEED);
	AddAnimation(ANIM_TYPE::BITE_LEAP, ResourceManager::SRC::BOSS_ANIM_BITE_2, ANIMATION_SPEED);
	AddAnimation(ANIM_TYPE::DEATH, ResourceManager::SRC::BOSS_ANIM_DEATH, ANIMATION_SPEED);
	AddAnimation(ANIM_TYPE::FIRE_BALL, ResourceManager::SRC::BOSS_ANIM_FIRE_BALL, ANIMATION_SPEED);
	AddAnimation(ANIM_TYPE::FLY_FIRE, ResourceManager::SRC::BOSS_ANIM_FLY_FIRE, ANIMATION_SPEED);
	AddAnimation(ANIM_TYPE::IDLE_1, ResourceManager::SRC::BOSS_ANIM_IDLE_1, ANIMATION_SPEED);
	AddAnimation(ANIM_TYPE::IDLE_2, ResourceManager::SRC::BOSS_ANIM_IDLE_2, ANIMATION_SPEED);
	AddAnimation(ANIM_TYPE::IDLE_3, ResourceManager::SRC::BOSS_ANIM_IDLE_3, ANIMATION_SPEED);
	AddAnimation(ANIM_TYPE::IMPACT_STRONG, ResourceManager::SRC::BOSS_ANIM_IMPACT_STRONG, ANIMATION_SPEED);
	AddAnimation(ANIM_TYPE::IMPACT_WEAK, ResourceManager::SRC::BOSS_ANIM_IMPACT_WEAK, ANIMATION_SPEED);
	AddAnimation(ANIM_TYPE::REPOSE, ResourceManager::SRC::BOSS_ANIM_REPOSE, ANIMATION_SPEED);
	AddAnimation(ANIM_TYPE::ROAR, ResourceManager::SRC::BOSS_ANIM_ROAR, ANIMATION_SPEED);
	AddAnimation(ANIM_TYPE::RUN, ResourceManager::SRC::BOSS_ANIM_RUN, ANIMATION_SPEED);
	AddAnimation(ANIM_TYPE::TAIL_1, ResourceManager::SRC::BOSS_ANIM_TAIL_1, ANIMATION_SPEED);
	AddAnimation(ANIM_TYPE::TAIL_2, ResourceManager::SRC::BOSS_ANIM_TAIL_2, ANIMATION_SPEED);
	AddAnimation(ANIM_TYPE::TAKEOFF, ResourceManager::SRC::BOSS_ANIM_TAKEOFF, ANIMATION_SPEED);
	AddAnimation(ANIM_TYPE::TOLAND, ResourceManager::SRC::BOSS_ANIM_TORAND, ANIMATION_SPEED);
	AddAnimation(ANIM_TYPE::TURNLEFT, ResourceManager::SRC::BOSS_ANIM_TURNLEFT, TURN_ANIMATION_SPEED);
	AddAnimation(ANIM_TYPE::TURNRIGHT, ResourceManager::SRC::BOSS_ANIM_TURNRIGHT, TURN_ANIMATION_SPEED);
	AddAnimation(ANIM_TYPE::WALK, ResourceManager::SRC::BOSS_ANIM_WALK, ANIMATION_SPEED);
	animationController_->SetRootFrame(MV1SearchFrame(modelId_, "Root"));
	animationController_->SetCancelRootMove(static_cast<int>(ANIM_TYPE::RUN));
	animationController_->SetCancelRootMove(static_cast<int>(ANIM_TYPE::WALK));
	animationController_->SetCancelRootMove(static_cast<int>(ANIM_TYPE::BITE));
	animationController_->SetCancelRootMove(static_cast<int>(ANIM_TYPE::BITE_LEAP));
	animationController_->SetCancelRootMove(static_cast<int>(ANIM_TYPE::TURNLEFT));
	animationController_->SetCancelRootMove(static_cast<int>(ANIM_TYPE::TURNRIGHT));

	// 旋回アニメは腰の回転を打ち消し、向きはコードで回す
	animationController_->SetCancelRootRot(static_cast<int>(ANIM_TYPE::TURNLEFT));
	animationController_->SetCancelRootRot(static_cast<int>(ANIM_TYPE::TURNRIGHT));
}

void Boss::InitPost(void)
{
	// スキンメッシュ用のシェーダーを準備
	InitSkinMeshShader();

	// ステートの追加
	state_.Register(BOSS_STATE::IDLE, std::make_unique<BossIdleState>());
	state_.Register(BOSS_STATE::ATTACK, std::make_unique<BossAttackState>());
	state_.Register(BOSS_STATE::DEAD, std::make_unique<BossDeadState>());
	state_.Register(BOSS_STATE::TURN, std::make_unique<BossTurnState>());
	state_.Register(BOSS_STATE::FLINCH, std::make_unique<BossFlinchState>());
	state_.Register(BOSS_STATE::ROAR, std::make_unique<BossRoarState>());
	state_.Start(BOSS_STATE::IDLE);

	// HPを満タンにして、0になったときの通知先を登録する
	health_.Init(MAX_HP);
	health_.SetOnDead([this]() { OnDead(); });

	// 攻撃パラメータの設定
	InitAttackParam();

	// 攻撃の判定のボーンを準備
	InitAttackSegments();

	GaugeParam flinchParam;
	flinchParam.max = FLINCH_GAUGE_MAX;
	flinchParam.changePerFrame = FLINCH_DECAY_PER_FRAME;
	flinchParam.waitFrameMax = FLINCH_DECAY_WAIT;
	flinchGauge_.Init(flinchParam);
	flinchGauge_.SetOnFull([this]()
	{
		// 怒り中に怯ませたら、怒りも解除（プレイヤーへのごほうび）
		if (isRage_) EndRage();

		// 吠える前に怯ませたら、吠える予定も取り消す
		isRoarPending_ = false;

		state_.RequestState(BOSS_STATE::FLINCH);
	});

	// 怒りゲージ（自然には減らない）
	GaugeParam rageParam;
	rageParam.max = RAGE_GAUGE_MAX;
	rageGauge_.Init(rageParam);
	// 満タンになっても、今の動きは止めず、次の待機で吠えてから怒る
	rageGauge_.SetOnFull([this]() { isRoarPending_ = true; });

	attackSelector_.AddCandidate(BOSS_ATTACK_ID::BITE, 0.0f, NEAR_RADIUS, 80.0f);
	attackSelector_.AddCandidate(BOSS_ATTACK_ID::TAIL_RIGHT, 0.0f, 700.0f, 10.0f);
	attackSelector_.AddCandidate(BOSS_ATTACK_ID::TAIL_LEFT, 0.0f, 700.0f, 10.0f);
	attackSelector_.AddCandidate(BOSS_ATTACK_ID::RUSH, 700.0f, FAR_RADIUS, 30.0f);
	attackSelector_.AddCandidate(BOSS_ATTACK_ID::FIRE_BALL, 800.0f, FAR_RADIUS, 10.0f);
	attackSelector_.AddCandidate(BOSS_ATTACK_ID::FLY_FIRE, 800.0f, FAR_RADIUS, 20.0f);
	attackSelector_.AddCandidate(BOSS_ATTACK_ID::LEAP_BITE, 700.0f, FAR_RADIUS, 40.0f);

	mouthFrameIndex_ = MV1SearchFrame(modelId_, MOUTH_FRAME_NAME);
}

void Boss::InitParts(void)
{
	// 傷口の位置をモデルの表面に合わせるため、モデルの当たり判定情報を作っておく
	// （アニメ後の形への更新は、傷口ができた瞬間だけ行う）
	MV1SetupCollInfo(modelId_, -1);

	for (const auto& param : PART_PARAMS)
	{
		parts_.push_back(std::make_unique<ColliderPart>(modelId_, param,this));
	}
}

void Boss::InitPushboxes(void)
{
	for (const auto& param : PUSHBOX_PARAMS)
	{
		pushboxes_.push_back(std::make_unique<Pushbox>(modelId_, param));
	}
}

void Boss::OnDead(void)
{
	// 死亡は外部から切り替えを依頼
	state_.RequestState(BOSS_STATE::DEAD);
}

void Boss::InitAttackParam(void)
{
	// 噛みつき
	// ---------------------------------------
	AttackParam& bite = attackParams_[static_cast<int>(BOSS_ATTACK_ID::BITE)];
	bite.animType = static_cast<int>(ANIM_TYPE::BITE);
	bite.damage = 10;

	// 頭のカプセル
	AttackHitVolume headVolume;
	headVolume.startFrameName = "Tongue_2";
	headVolume.endFrameName = "Tongue_3";
	headVolume.radius = 80.0f;
	headVolume.activeStart = 40.0f;
	headVolume.activeEnd = 42.0f;
	bite.hitVolumes.push_back(headVolume);

	// 溜めと隙
	bite.windupFrame = 35;
	bite.recoveryFrame = 20;

	// 突進
	// ---------------------------------------
	AttackParam& rush = attackParams_[static_cast<int>(BOSS_ATTACK_ID::RUSH)];
	rush.animType = static_cast<int>(ANIM_TYPE::RUN);
	rush.damage = 20;

	// 頭のカプセル
	AttackHitVolume rushHeadVolume;
	rushHeadVolume.startFrameName = "Jaw";
	rushHeadVolume.endFrameName = "Tongue_3";
	rushHeadVolume.radius = 100.0f;
	rush.hitVolumes.push_back(rushHeadVolume);

	// 胴のカプセル
	AttackHitVolume rushBodyVolume;
	rushBodyVolume.startFrameName = "Chest";
	rushBodyVolume.endFrameName = "Tail_01";
	rushBodyVolume.radius = 160.0f;
	rush.hitVolumes.push_back(rushBodyVolume);

	// 溜めと隙
	rush.windupFrame = 60;
	rush.windupAnimRate = 0.2f;
	rush.recoveryFrame = 100;
	rush.isManualActive = true;

	// 被弾リアクションと吹き飛ばし量
	rush.reaction = HIT_REACTION::KNOCKBACK;
	rush.knockbackSpeed = 50.0f;
	rush.knockbackSideRate = 1.5f;

	// 尻尾打ち付け（左右）
	// ---------------------------------------
	AttackParam& tailRight = attackParams_[static_cast<int>(BOSS_ATTACK_ID::TAIL_RIGHT)];
	tailRight.animType = static_cast<int>(ANIM_TYPE::TAIL_1);
	tailRight.damage = 10;
	tailRight.knockbackSide = KNOCKBACK_SIDE::LEFT;

	// 尻尾全体のカプセル
	AttackHitVolume tailVolume;
	tailVolume.startFrameName = "Tail_01";
	tailVolume.endFrameName = "Tail_05";
	tailVolume.radius = 60.0f;
	tailVolume.activeStart = 24.0f;
	tailVolume.activeEnd = 30.0f;
	tailRight.hitVolumes.push_back(tailVolume);

	// 溜めと隙
	tailRight.windupFrame = 23;
	tailRight.recoveryFrame = 10;

	// 被弾リアクションと吹き飛ばし量
	tailRight.reaction = HIT_REACTION::KNOCKBACK;
	tailRight.knockbackSpeed = 50.0f;
	tailRight.knockbackSideRate = 0.7f;

	AttackParam& tailLeft = attackParams_[static_cast<int>(BOSS_ATTACK_ID::TAIL_LEFT)];
	tailLeft.animType = static_cast<int>(ANIM_TYPE::TAIL_2);
	tailLeft.damage = 10;
	tailLeft.knockbackSide = KNOCKBACK_SIDE::RIGHT;

	tailLeft.hitVolumes.push_back(tailVolume);

	tailVolume.startFrameName = "Tail_05";
	tailVolume.endFrameName = "Tail_09";
	tailRight.hitVolumes.push_back(tailVolume);
	tailLeft.hitVolumes.push_back(tailVolume);

	// 溜めと隙
	tailLeft.windupFrame = 23;
	tailLeft.recoveryFrame = 10;

	// 被弾リアクションと吹き飛ばし量
	tailLeft.reaction = HIT_REACTION::KNOCKBACK;
	tailLeft.knockbackSpeed = 50.0f;
	tailLeft.knockbackSideRate = 0.7f;

	// 単発ブレス
	// ---------------------------------------
	AttackParam& fireball = attackParams_[static_cast<int>(BOSS_ATTACK_ID::FIRE_BALL)];
	fireball.animType = static_cast<int>(ANIM_TYPE::FIRE_BALL);
	fireball.damage = 20;

	// 溜めと隙
	fireball.windupFrame = 60;
	fireball.recoveryFrame = 100;
	fireball.isManualActive = true;

	// 被弾リアクションと吹き飛ばし量
	fireball.reaction = HIT_REACTION::KNOCKBACK;
	fireball.knockbackSpeed = 30.0f;
	fireball.knockbackSideRate = 0.5f;

	// 空中ブレス
	// ---------------------------------------
	AttackParam& flyFire = attackParams_[static_cast<int>(BOSS_ATTACK_ID::FLY_FIRE)];
	flyFire.windupAnimType = static_cast<int>(ANIM_TYPE::TAKEOFF);
	flyFire.animType = static_cast<int>(ANIM_TYPE::FLY_FIRE);
	flyFire.recoveryAnimType = static_cast<int>(ANIM_TYPE::TOLAND);
	flyFire.damage = 30;

	// 溜めと隙
	flyFire.windupFrame = 70;
	flyFire.recoveryFrame = 60;
	flyFire.isManualActive = true;

	// 被弾リアクションと吹き飛ばし量
	flyFire.reaction = HIT_REACTION::KNOCKBACK;
	flyFire.knockbackSpeed = 30.0f;
	flyFire.knockbackSideRate = 0.5f;

	// 飛びつき噛みつき
	// ---------------------------------------
	AttackParam& leapBite = attackParams_[static_cast<int>(BOSS_ATTACK_ID::LEAP_BITE)];
	leapBite.animType = static_cast<int>(ANIM_TYPE::BITE_LEAP);
	leapBite.damage = 10;
	headVolume.activeStart = 32.0f;
	headVolume.activeEnd = 36.0f;

	// 頭のカプセル
	leapBite.hitVolumes.push_back(headVolume);

	// 溜めと隙
	leapBite.windupFrame = 23;
	leapBite.recoveryFrame = 20;

	// 被弾リアクションと吹き飛ばし量
	leapBite.reaction = HIT_REACTION::KNOCKBACK;
	leapBite.knockbackSpeed = 30.0f;
	leapBite.knockbackSideRate = 0.7f;

	// 攻撃ごとの動き
	attackActions_[static_cast<int>(BOSS_ATTACK_ID::BITE)] = std::make_unique<BossBiteAction>();
	attackActions_[static_cast<int>(BOSS_ATTACK_ID::RUSH)] = std::make_unique<BossRushAction>();
	attackActions_[static_cast<int>(BOSS_ATTACK_ID::TAIL_RIGHT)] = std::make_unique<BossTailSwipeAction>();
	attackActions_[static_cast<int>(BOSS_ATTACK_ID::TAIL_LEFT)] = std::make_unique<BossTailSwipeAction>();
	attackActions_[static_cast<int>(BOSS_ATTACK_ID::FIRE_BALL)] = std::make_unique<BossFireballAction>();
	attackActions_[static_cast<int>(BOSS_ATTACK_ID::FLY_FIRE)] = std::make_unique<BossFlyFireAction>();
	attackActions_[static_cast<int>(BOSS_ATTACK_ID::LEAP_BITE)] = std::make_unique<BossLeapBiteAction>();
}

void Boss::InitAttackSegments(void)
{
	for (int attackIndex = 0; attackIndex < static_cast<int>(BOSS_ATTACK_ID::MAX); attackIndex++)
	{
		InitSegmentsOfAttack(attackIndex);
	}
}

void Boss::InitSegmentsOfAttack(int attackIndex)
{
	// この攻撃のデータ
	const AttackParam& param = attackParams_[attackIndex];

	// この攻撃の判定のボーン（判定の数だけ用意する）
	std::vector<BoneSegment>& segments = attackSegments_[attackIndex];
	segments.resize(param.hitVolumes.size());

	for (int volumeIndex = 0; volumeIndex < static_cast<int>(param.hitVolumes.size()); volumeIndex++)
	{
		// この判定のボーン名
		const AttackHitVolume& volume = param.hitVolumes[volumeIndex];

		// ボーンを探す
		segments[volumeIndex].Init(modelId_, volume.startFrameName, volume.endFrameName);
	}
}

void Boss::UpdateAttackCapsules(void)
{
	// 攻撃中でなければ何もしない
	if (!attackController_.IsAttacking()) return;
	if (nextAttackId_ == BOSS_ATTACK_ID::NONE) return;

	// 今の攻撃の判定のボーン
	std::vector<BoneSegment>& segments = attackSegments_[static_cast<int>(nextAttackId_)];

	for (int volumeIndex = 0; volumeIndex < static_cast<int>(segments.size()); volumeIndex++)
	{
		// 今のアニメのボーン位置を取って、カプセルに渡す
		segments[volumeIndex].Update();
		attackController_.SetCapsulePos(
			volumeIndex, segments[volumeIndex].GetStartPos(), segments[volumeIndex].GetEndPos());
	}
}

void Boss::UpdateFireballs(void)
{
	// 全部の火の玉を進める
	for (auto& fireball : fireballs_)
	{
		fireball->Update();
	}

	// 消えた火の玉を後ろに寄せて、その先頭の位置を受け取る
	auto removeBegin = std::remove_if(fireballs_.begin(), fireballs_.end(),
		[](const std::unique_ptr<BossFireball>& fireball)
		{
			return !fireball->IsAlive();
		});

	// 後ろに寄せた分を一覧から消す
	fireballs_.erase(removeBegin, fireballs_.end());
}

bool Boss::ShouldTurnToPlayer(void) const
{
	// 正面にいるので、振り向かない
	if (targetSide_ == TARGET_SIDE::FRONT) return false;

	return true;
}

void Boss::FacePlayer(void)
{
	// プレイヤーがいなければ何もしない
	if (player_ == nullptr) return;

	// ボスからプレイヤーへのベクトル
	VECTOR dir = VSub(player_->GetPos(), pos_);

	// 左右の角度だけ扱うため、上下の成分を0にする
	dir.y = 0.0f;

	// 同じ位置にいたら、向きを変えない
	if (Math::EqualsVZero(dir)) return;

	// 向きを変える
	moveDir_ = VNorm(dir);
}

float Boss::CalcDistanceToPlayer(void) const
{
	// プレイヤーがいなければ、どの攻撃も届かない遠いところを設定する
	if (player_ == nullptr) return (std::numeric_limits<float>::max)();

	VECTOR playerPos = player_->GetPos();
	VECTOR bossPos = pos_;

	// XZで距離を出すため、Y軸は0.0ｆにする
	playerPos.y = bossPos.y = 0.0f;

	return static_cast<float>(Math::Distance(playerPos, bossPos));
}

TARGET_SIDE Boss::CalcSideToPlayer(void) const
{
	// 判定できないので、前にいる扱いにする
	if (player_ == nullptr) return TARGET_SIDE::FRONT;

	// ボスからプレイヤーへのベクトルを作る
	VECTOR playerPos = player_->GetPos();
	VECTOR dir = VSub(playerPos, pos_);

	// 左右の角度だけ扱うため、上下の成分を0にする
	dir.y = 0.0f;

	// 方向が出せないので、前にいる扱いにする
	if (Math::EqualsVZero(dir)) return TARGET_SIDE::FRONT;

	// ボスからプレイヤーへの向き
	VECTOR toPlayerDir = VNorm(dir);

	// ボスが今向いている向き
	VECTOR bossForwardFlat = moveDir_;
	bossForwardFlat.y = 0.0f;

	// 方向が出せないので、前にいる扱いにする
	if (Math::EqualsVZero(bossForwardFlat)) return TARGET_SIDE::FRONT;
	VECTOR bossForward = VNorm(bossForwardFlat);

	// ボスの正面とプレイヤーへの向きがどれだけそろっているか
	float forwardDot = VDot(toPlayerDir, bossForward);

	// 正面とみなす内積の下限
	float frontDotMin = cosf(Math::Deg2Rad(FRONT_ANGLE_DEG));
	
	// // 正面の角度以内にいるので、正面
	if (forwardDot >= frontDotMin) return TARGET_SIDE::FRONT;

	// 後ろとみなす内積の上限
	float backDotMax = cosf(Math::Deg2Rad(BACK_ANGLE_DEG));

	// 正面から135°以上ずれているので、後ろ
	if (forwardDot <= backDotMax) return TARGET_SIDE::BACK;

	// ボスの正面とプレイヤーへの向きの外積
	VECTOR sideCross = VCross(bossForward, toPlayerDir);

	// Yがプラスなら、プレイヤーは右
	if (sideCross.y > 0.0f) return TARGET_SIDE::RIGHT;

	return TARGET_SIDE::LEFT;
}

void Boss::RotateMoveDir(float addRad)
{
	// 移動方向をY軸まわりに回す
	moveDir_ = VTransform(moveDir_, MGetRotY(addRad));
}

bool Boss::IsPlayerKnockedDown(void) const
{
	// プレイヤーがいなければ、倒れていない
	if (player_ == nullptr) return false;

	return player_->IsPlayerKnockedDown();
}

void Boss::ShootFireball(void)
{
	// 撃つ瞬間に口の炎を消す
	StopMouthFire();

	// プレイヤーがいなければ撃たない
	if (player_ == nullptr) return;

	// 口のフレームが見つかっていなければ撃たない
	if (mouthFrameIndex_ == -1) return;

	// 口の位置（ワールド座標）
	VECTOR mouthPos = MV1GetFramePosition(modelId_, mouthFrameIndex_);

	// 狙う位置（プレイヤーの足元から少し上）
	VECTOR aimPos = player_->GetPos();
	aimPos.y += FIREBALL_AIM_HEIGHT;

	// 口から狙う位置までの差
	VECTOR toAim = VSub(aimPos, mouthPos);

	// 狙う位置までの水平の距離
	VECTOR toAimFlat = toAim;
	toAimFlat.y = 0.0f;
	float flatDistance = VSize(toAimFlat);

	// ボスが向いている向き（水平）
	VECTOR forwardFlat = moveDir_;
	forwardFlat.y = 0.0f;
	if (Math::EqualsVZero(forwardFlat)) return;
	forwardFlat = VNorm(forwardFlat);

	// 左右はボスの正面に飛ばし、上下だけ狙う位置の高さに合わせる
	VECTOR shootDir = VScale(forwardFlat, flatDistance);
	shootDir.y = toAim.y;

	// ダメージと吹き飛ばしは攻撃データから取る
	fireballs_.push_back(std::make_unique<BossFireball>(mouthPos, shootDir, GetCurrentAttackParam()));
}

void Boss::StartMouthFire(EFFECT_ID effectId)
{
	// 口のフレームが見つかっていなければ出さない
	if (mouthFrameIndex_ == -1) return;

	// 前の炎が残っていたら消してから出し直す
	StopMouthFire();

	// 口の両端に1つずつ出す
	for (int i = 0; i < MOUTH_FIRE_NUM; i++)
	{
		mouthFireHandles_[i] = EffectManager::GetInstance()->Play(effectId, CalcMouthFirePos(i));
	}
}

void Boss::StopMouthFire(void)
{
	for (int& handle : mouthFireHandles_)
	{
		// 出していなければ何もしない
		if (handle == -1) continue;

		EffectManager::GetInstance()->Stop(handle);
		handle = -1;
	}
}

void Boss::UpdateMouthFire(void)
{
	for (int i = 0; i < MOUTH_FIRE_NUM; i++)
	{
		// 出していなければ何もしない
		if (mouthFireHandles_[i] == -1) continue;

		// アニメを更新した後の口の端の位置に合わせる
		EffectManager::GetInstance()->SetPos(mouthFireHandles_[i], CalcMouthFirePos(i));
	}
}

VECTOR Boss::CalcMouthFirePos(int index) const
{
	// Jawボーンの今の位置・向きを表す行列
	MATRIX jawMat = MV1GetFrameLocalWorldMatrix(modelId_, mouthFrameIndex_);

	// ボーンから見たずらし量を、ワールド座標に直す（口が開いたり首が動いても付いていく）
	return VTransform(MOUTH_FIRE_LOCAL_OFFSETS[index], jawMat);
}