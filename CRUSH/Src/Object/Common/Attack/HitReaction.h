#pragma once

// 被弾した時の反応
enum class HIT_REACTION
{
	FLINCH,		// その場でひるむ
	KNOCKBACK,	// 吹き飛ぶ
};

// 吹き飛ばすときの横の向き
enum class KNOCKBACK_SIDE
{
	AUTO,	// 当たった側がいる方へ
	LEFT,	// 攻撃した側から見て左へ
	RIGHT,	// 攻撃した側から見て右へ
};