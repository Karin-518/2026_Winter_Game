#include "EffectTable.h"

namespace EffectTable
{
	const std::unordered_map<EFFECT_ID, EffectInfo> Table =
	{
		{ EFFECT_ID::HIT_SPARK,{ ResourceManager::SRC::EFFECT_HIT_SPARK, 150.0f } },
		{ EFFECT_ID::RUSH_DUST,{ ResourceManager::SRC::EFFECT_RUSH_DUST, 100.0f } },
		{ EFFECT_ID::FIREBALL,{ ResourceManager::SRC::EFFECT_FIREBALL, 200.0f } },
		{ EFFECT_ID::EXPLOSION,{ ResourceManager::SRC::EFFECT_EXPLOSION, 150.0f } },
	};
}