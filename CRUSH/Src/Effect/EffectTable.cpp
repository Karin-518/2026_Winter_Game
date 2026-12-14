#include "EffectTable.h"

namespace EffectTable
{
	const std::unordered_map<EFFECT_ID, EffectInfo> Table =
	{
		{ EFFECT_ID::HIT_SPARK,{ ResourceManager::SRC::EFFECT_HIT_SPARK, 300.0f } },
		{ EFFECT_ID::RUSH_DUST,{ ResourceManager::SRC::EFFECT_RUSH_DUST, 100.0f } },
		{ EFFECT_ID::FIREBALL,{ ResourceManager::SRC::EFFECT_FIREBALL, 200.0f } },
		{ EFFECT_ID::EXPLOSION,{ ResourceManager::SRC::EFFECT_EXPLOSION, 300.0f } },
		{ EFFECT_ID::MOUTH_FIRE_FLY,{ ResourceManager::SRC::EFFECT_MOUTH_FIRE_FLY, 80.0f } },
		{ EFFECT_ID::MOUTH_FIRE_GROUND,{ ResourceManager::SRC::EFFECT_MOUTH_FIRE_GROUND, 120.0f } },
		{ EFFECT_ID::PLAYER_HIT,{ ResourceManager::SRC::EFFECT_PLAYER_HIT, 250.0f } },
		{ EFFECT_ID::PLAYER_DASH_DUST,{ ResourceManager::SRC::EFFECT_PLAYER_DASH_DUST, 50.0f } },
		{ EFFECT_ID::PLAYER_DASH_DUST,{ ResourceManager::SRC::EFFECT_PLAYER_DASH_DUST, 50.0f } },
		{ EFFECT_ID::BOSS_LAND_DUST,{ ResourceManager::SRC::EFFECT_BOSS_LAND_DUST, 150.0f } },
		{ EFFECT_ID::BOSS_TAKEOFF_DUST,{ ResourceManager::SRC::EFFECT_BOSS_TAKEOFF_DUST, 100.0f } },
		{ EFFECT_ID::GROUND_IMPACT,{ ResourceManager::SRC::EFFECT_GROUND_IMPACT, 150.0f } },
	};
}