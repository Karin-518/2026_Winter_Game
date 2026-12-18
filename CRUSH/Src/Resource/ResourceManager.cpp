#include <DxLib.h>
#include "../Application.h"

#include "ResourceManager.h"

ResourceManager* ResourceManager::instance_ = nullptr;

ResourceManager::ResourceManager(void)
{
}

ResourceManager::~ResourceManager(void)
{
	// 読み込んだものを解放してから、登録を消す
	Release();

	for (auto& [src, res] : resources_)
	{
		delete res;
	}
	resources_.clear();
}

void ResourceManager::Init(void)
{
	// プレイヤー系
	Register(SRC::PLAYER, Resource::TYPE::MODEL, Application::PATH_MODEL + "Player/Warrior.mv1");
	Register(SRC::PLAYER_SWORD, Resource::TYPE::MODEL, Application::PATH_MODEL + "Player/sword.mv1");
	Register(SRC::PLAYER_ANIM_IDLE, Resource::TYPE::MODEL, Application::PATH_MODEL + "Player/Animations/Idle.mv1");
	Register(SRC::PLAYER_ANIM_WALK, Resource::TYPE::MODEL, Application::PATH_MODEL + "Player/Animations/Walk.mv1");
	Register(SRC::PLAYER_ANIM_RUN, Resource::TYPE::MODEL, Application::PATH_MODEL + "Player/Animations/Run.mv1");
	Register(SRC::PLAYER_ANIM_ATTACK_1, Resource::TYPE::MODEL, Application::PATH_MODEL + "Player/Animations/Attack1.mv1");
	Register(SRC::PLAYER_ANIM_ATTACK_2, Resource::TYPE::MODEL, Application::PATH_MODEL + "Player/Animations/Attack2.mv1");
	Register(SRC::PLAYER_ANIM_ATTACK_3, Resource::TYPE::MODEL, Application::PATH_MODEL + "Player/Animations/Attack3.mv1");
	Register(SRC::PLAYER_ANIM_ROLL, Resource::TYPE::MODEL, Application::PATH_MODEL + "Player/Animations/Roll.mv1");
	Register(SRC::PLAYER_ANIM_HIT, Resource::TYPE::MODEL, Application::PATH_MODEL + "Player/Animations/Hit.mv1");
	Register(SRC::PLAYER_ANIM_DEATH, Resource::TYPE::MODEL, Application::PATH_MODEL + "Player/Animations/Death.mv1");
	Register(SRC::PLAYER_ANIM_KNOCKBACK, Resource::TYPE::MODEL, Application::PATH_MODEL + "Player/Animations/Knockback.mv1");
	Register(SRC::PLAYER_ANIM_STANDING, Resource::TYPE::MODEL, Application::PATH_MODEL + "Player/Animations/Standing.mv1");

	// ボス系
	Register(SRC::BOSS, Resource::TYPE::MODEL, Application::PATH_MODEL + "Boss/Wyvern.mv1");
	Register(SRC::BOSS_ANIM_BITE_1, Resource::TYPE::MODEL, Application::PATH_MODEL + "Boss/Animations/Bite01.mv1");
	Register(SRC::BOSS_ANIM_BITE_2, Resource::TYPE::MODEL, Application::PATH_MODEL + "Boss/Animations/Bite02.mv1");
	Register(SRC::BOSS_ANIM_DEATH, Resource::TYPE::MODEL, Application::PATH_MODEL + "Boss/Animations/Death.mv1");
	Register(SRC::BOSS_ANIM_FIRE_BALL, Resource::TYPE::MODEL, Application::PATH_MODEL + "Boss/Animations/FireBall.mv1");
	Register(SRC::BOSS_ANIM_FLY_FIRE, Resource::TYPE::MODEL, Application::PATH_MODEL + "Boss/Animations/FlyFire.mv1");
	Register(SRC::BOSS_ANIM_IDLE_1, Resource::TYPE::MODEL, Application::PATH_MODEL + "Boss/Animations/Idle01.mv1");
	Register(SRC::BOSS_ANIM_IDLE_2, Resource::TYPE::MODEL, Application::PATH_MODEL + "Boss/Animations/Idle02.mv1");
	Register(SRC::BOSS_ANIM_IDLE_3, Resource::TYPE::MODEL, Application::PATH_MODEL + "Boss/Animations/Idle03.mv1");
	Register(SRC::BOSS_ANIM_IMPACT_STRONG, Resource::TYPE::MODEL, Application::PATH_MODEL + "Boss/Animations/ImpactStrong.mv1");
	Register(SRC::BOSS_ANIM_IMPACT_WEAK, Resource::TYPE::MODEL, Application::PATH_MODEL + "Boss/Animations/ImpactWeak.mv1");
	Register(SRC::BOSS_ANIM_REPOSE, Resource::TYPE::MODEL, Application::PATH_MODEL + "Boss/Animations/Repose.mv1");
	Register(SRC::BOSS_ANIM_ROAR, Resource::TYPE::MODEL, Application::PATH_MODEL + "Boss/Animations/Roar.mv1");
	Register(SRC::BOSS_ANIM_RUN, Resource::TYPE::MODEL, Application::PATH_MODEL + "Boss/Animations/Run.mv1");
	Register(SRC::BOSS_ANIM_TAIL_1, Resource::TYPE::MODEL, Application::PATH_MODEL + "Boss/Animations/Tail01.mv1");
	Register(SRC::BOSS_ANIM_TAIL_2, Resource::TYPE::MODEL, Application::PATH_MODEL + "Boss/Animations/Tail02.mv1");
	Register(SRC::BOSS_ANIM_TAKEOFF, Resource::TYPE::MODEL, Application::PATH_MODEL + "Boss/Animations/Takeoff.mv1");
	Register(SRC::BOSS_ANIM_TORAND, Resource::TYPE::MODEL, Application::PATH_MODEL + "Boss/Animations/ToLand.mv1");
	Register(SRC::BOSS_ANIM_TURNLEFT, Resource::TYPE::MODEL, Application::PATH_MODEL + "Boss/Animations/TurnLeft.mv1");
	Register(SRC::BOSS_ANIM_TURNRIGHT, Resource::TYPE::MODEL, Application::PATH_MODEL + "Boss/Animations/TurnRight.mv1");
	Register(SRC::BOSS_ANIM_WALK, Resource::TYPE::MODEL, Application::PATH_MODEL + "Boss/Animations/Walk.mv1");

	// ステージ系
	Register(SRC::STAGE_GROUND, Resource::TYPE::MODEL, Application::PATH_MODEL + "Stage/Forest_Ground.mv1");
	Register(SRC::STAGE_FERN_A, Resource::TYPE::MODEL, Application::PATH_MODEL + "Stage/Fern_A.mv1");
	Register(SRC::STAGE_FERN_B, Resource::TYPE::MODEL, Application::PATH_MODEL + "Stage/Fern_B.mv1");
	Register(SRC::STAGE_FERN_C, Resource::TYPE::MODEL, Application::PATH_MODEL + "Stage/Fern_C.mv1");
	Register(SRC::STAGE_FLOWER_B, Resource::TYPE::MODEL, Application::PATH_MODEL + "Stage/Flower_White_B.mv1");
	Register(SRC::STAGE_FLOWER_C, Resource::TYPE::MODEL, Application::PATH_MODEL + "Stage/Flower_White_C.mv1");
	Register(SRC::STAGE_FLOWER_G, Resource::TYPE::MODEL, Application::PATH_MODEL + "Stage/Flower_Yellow_G.mv1");
	Register(SRC::STAGE_GRASS_B, Resource::TYPE::MODEL, Application::PATH_MODEL + "Stage/Grass_B.mv1");
	Register(SRC::STAGE_GRASS_C, Resource::TYPE::MODEL, Application::PATH_MODEL + "Stage/Grass_C.mv1");
	Register(SRC::STAGE_GRASS_TALL, Resource::TYPE::MODEL, Application::PATH_MODEL + "Stage/Grass_Tall.mv1");
	Register(SRC::STAGE_LEDGE, Resource::TYPE::MODEL, Application::PATH_MODEL + "Stage/Ledge.mv1");
	Register(SRC::STAGE_LOG, Resource::TYPE::MODEL, Application::PATH_MODEL + "Stage/Log.mv1");
	Register(SRC::STAGE_ROCK_LARGE, Resource::TYPE::MODEL, Application::PATH_MODEL + "Stage/Rock_Large.mv1");
	Register(SRC::STAGE_ROCK_SMALL, Resource::TYPE::MODEL, Application::PATH_MODEL + "Stage/Rock_Small.mv1");
	Register(SRC::STAGE_TREE_A, Resource::TYPE::MODEL, Application::PATH_MODEL + "Stage/Tree_A.mv1");
	Register(SRC::STAGE_TREE_B, Resource::TYPE::MODEL, Application::PATH_MODEL + "Stage/Tree_B.mv1");

	Register(SRC::SKYDOME, Resource::TYPE::MODEL, Application::PATH_MODEL + "Skydome/Skydome.mv1");

	// タイトルロゴ
	Register(SRC::TITLE_LOGO, Resource::TYPE::IMG, Application::PATH_IMAGE + "Title/CRUSHLOGO.png");

	// ゲージ系の画像
	Register(SRC::GAUGE_FRAME, Resource::TYPE::IMG, Application::PATH_IMAGE + "GameScene/Gauge/frame.png");
	Register(SRC::GAUGE_BAR_RED, Resource::TYPE::IMG, Application::PATH_IMAGE + "GameScene/Gauge/redBar.png");
	Register(SRC::GAUGE_BAR_GREEN, Resource::TYPE::IMG, Application::PATH_IMAGE + "GameScene/Gauge/greenBar.png");
	Register(SRC::GAUGE_BAR_YELLOW, Resource::TYPE::IMG, Application::PATH_IMAGE + "GameScene/Gauge/yellowBar.png");
	Register(SRC::GUIDE_KEYBOARD, Resource::TYPE::IMG, Application::PATH_IMAGE + "GameScene/Guide/controlGuide_Keyboard.png");
	Register(SRC::GUIDE_PAD, Resource::TYPE::IMG, Application::PATH_IMAGE + "GameScene/Guide/controlGuide_Pad.png");
	Register(SRC::BOSS_NAME, Resource::TYPE::IMG, Application::PATH_IMAGE + "GameScene/Gauge/bossName.png");

	// エフェクト系
	Register(SRC::EFFECT_HIT_SPARK, Resource::TYPE::EFFEKSEER, Application::PATH_EFFECT + "HitSpark.efkefc");
	Register(SRC::EFFECT_RUSH_DUST, Resource::TYPE::EFFEKSEER, Application::PATH_EFFECT + "Dust.efkefc");
	Register(SRC::EFFECT_FIREBALL, Resource::TYPE::EFFEKSEER, Application::PATH_EFFECT + "Fireball.efkefc");
	Register(SRC::EFFECT_EXPLOSION, Resource::TYPE::EFFEKSEER, Application::PATH_EFFECT + "Explosion.efkefc");
	Register(SRC::EFFECT_MOUTH_FIRE_FLY, Resource::TYPE::EFFEKSEER, Application::PATH_EFFECT + "MouthFire_Fly.efkefc");
	Register(SRC::EFFECT_MOUTH_FIRE_GROUND, Resource::TYPE::EFFEKSEER, Application::PATH_EFFECT + "MouthFire_Ground.efkefc");
	Register(SRC::EFFECT_PLAYER_HIT, Resource::TYPE::EFFEKSEER, Application::PATH_EFFECT + "HitPlayer.efkefc");
	Register(SRC::EFFECT_PLAYER_DASH_DUST, Resource::TYPE::EFFEKSEER, Application::PATH_EFFECT + "PlayerDashDust.efkefc");
	Register(SRC::EFFECT_BOSS_LAND_DUST, Resource::TYPE::EFFEKSEER, Application::PATH_EFFECT + "BossLandDust.efkefc");
	Register(SRC::EFFECT_BOSS_TAKEOFF_DUST, Resource::TYPE::EFFEKSEER, Application::PATH_EFFECT + "BossTakeoffDust.efkefc");
	Register(SRC::EFFECT_GROUND_IMPACT, Resource::TYPE::EFFEKSEER, Application::PATH_EFFECT + "GroundImpact.efkefc");
}

void ResourceManager::Release(void)
{
	for (auto& [src, res] : resources_)
	{
		res->Release();
	}
}

const Resource& ResourceManager::Load(SRC src)
{
	Resource* res = Find(src);

	// 登録されていない
	if (res == nullptr) return dummy_;

	res->Load();
	return *res;
}

int ResourceManager::LoadModelDuplicate(SRC src)
{
	Resource* res = Find(src);

	// 登録されていない
	if (res == nullptr) return -1;

	res->Load();
	return res->DuplicateModel();
}

void ResourceManager::Register(SRC src, Resource::TYPE type, const std::string& path)
{
	// 同じ名前で2回登録しない
	if (Find(src) != nullptr) return;

	resources_.emplace(src, new Resource(type, path));
}

Resource* ResourceManager::Find(SRC src) const
{
	const auto it = resources_.find(src);

	// 見つからない
	if (it == resources_.end()) return nullptr;

	return it->second;
}