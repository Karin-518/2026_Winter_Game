#pragma once
#include "../Resource/ResourceManager.h"

// エフェクトの種類
enum class EFFECT_ID
{
	HIT_SPARK,			// プレイヤーの攻撃がボスに当たったときのヒット火花
	RUSH_DUST,			// 突進の土煙
	FIREBALL,			// ファイアーボール
	EXPLOSION,			// ファイアーボールの爆発
	MOUTH_FIRE_FLY,		// 火の玉を撃つ前の、口の炎(飛んでいるとき)
	MOUTH_FIRE_GROUND,	// 火の玉を撃つ前の、口の炎(地上にいるとき)
	PLAYER_HIT,			// ボスの攻撃がプレイヤーに当たったときのヒット火花
	PLAYER_DASH_DUST,	// プレイヤーの足煙
	BOSS_LAND_DUST,		// ボスの着地の土煙
	BOSS_TAKEOFF_DUST,	// ボスの飛び立ちの土煙
	GROUND_IMPACT,		// プレイヤーの3段目の攻撃が地面についたとき
};

// エフェクト1種類分の情報
struct EffectInfo
{
	ResourceManager::SRC src;		// 読み込むリソース
	float scale;					// 再生するときの拡大率
};