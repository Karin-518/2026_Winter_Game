#pragma once
#include <map>
#include "Resource.h"

class ResourceManager
{
public:

	// リソース名
	enum class SRC
	{
		// モデル系
		// プレイヤー
		PLAYER,
		PLAYER_SWORD,
		PLAYER_ANIM_IDLE,
		PLAYER_ANIM_WALK,
		PLAYER_ANIM_RUN,
		PLAYER_ANIM_ATTACK_1,
		PLAYER_ANIM_ATTACK_2,
		PLAYER_ANIM_ATTACK_3,
		PLAYER_ANIM_ROLL,
		PLAYER_ANIM_HIT,
		PLAYER_ANIM_KNOCKBACK,
		PLAYER_ANIM_STANDING,
		PLAYER_ANIM_DEATH,

		// ボス
		BOSS,
		BOSS_ANIM_BITE_1,
		BOSS_ANIM_BITE_2,
		BOSS_ANIM_DEATH,
		BOSS_ANIM_FIRE_BALL,
		BOSS_ANIM_FLY_FIRE,
		BOSS_ANIM_IDLE_1,
		BOSS_ANIM_IDLE_2,
		BOSS_ANIM_IDLE_3,
		BOSS_ANIM_IMPACT_STRONG,
		BOSS_ANIM_IMPACT_WEAK,
		BOSS_ANIM_REPOSE,
		BOSS_ANIM_ROAR,
		BOSS_ANIM_RUN,
		BOSS_ANIM_TAIL_1,
		BOSS_ANIM_TAIL_2,
		BOSS_ANIM_TAKEOFF,
		BOSS_ANIM_TORAND,
		BOSS_ANIM_TURNLEFT,
		BOSS_ANIM_TURNRIGHT,
		BOSS_ANIM_WALK,

		// ステージ
		STAGE_GROUND,
		STAGE_FERN_A,
		STAGE_FERN_B,
		STAGE_FERN_C,
		STAGE_FLOWER_B,
		STAGE_FLOWER_C,
		STAGE_FLOWER_G,
		STAGE_GRASS_B,
		STAGE_GRASS_C,
		STAGE_GRASS_TALL,
		STAGE_LEDGE,
		STAGE_LOG,
		STAGE_ROCK_LARGE,
		STAGE_ROCK_SMALL,
		STAGE_TREE_A,
		STAGE_TREE_B,

		// スカイドーム
		SKYDOME,

		// 画像系
		TITLE_LOGO,
		GAUGE_FRAME,
		GAUGE_BAR_RED,
		GAUGE_BAR_GREEN,
		GAUGE_BAR_YELLOW,
		GUIDE_KEYBOARD,
		GUIDE_PAD,
		BOSS_NAME,

		// エフェクト系
		EFFECT_HIT_SPARK,
		EFFECT_RUSH_DUST,
		EFFECT_FIREBALL,
		EFFECT_EXPLOSION,
		EFFECT_MOUTH_FIRE_FLY,
		EFFECT_MOUTH_FIRE_GROUND,
		EFFECT_PLAYER_HIT,
		EFFECT_PLAYER_DASH_DUST,
		EFFECT_BOSS_LAND_DUST,
		EFFECT_BOSS_TAKEOFF_DUST,
		EFFECT_GROUND_IMPACT,
	};

	// シングルトン（生成・取得・削除）
	static void CreateInstance(void) { if (instance_ == nullptr) { instance_ = new ResourceManager(); } }
	static ResourceManager* GetInstance(void) { return instance_; }
	static void DeleteInstance(void) { if (instance_ != nullptr) { delete instance_; instance_ = nullptr; } }

	// 初期化
	void Init(void);

	// 解放(シーン切替時に一旦解放)
	void Release(void);

	// リソースのロード
	const Resource& Load(SRC src);

	// リソースの複製ロード(モデル用)
	int LoadModelDuplicate(SRC src);

private:

	// 静的インスタンス
	static ResourceManager* instance_;

	// 登録されているリソース
	std::map<SRC, Resource*> resources_;

	// 登録されていない名前を指定されたときに返す空のリソース
	Resource dummy_;

	// デフォルトコンストラクタをprivateにして、
	// 外部から生成できない様にする
	ResourceManager(void);

	// デストラクタも同様
	~ResourceManager(void);

	// コピー・ムーブ操作を禁止
	ResourceManager(const ResourceManager&) = delete;
	ResourceManager& operator=(const ResourceManager&) = delete;
	ResourceManager(ResourceManager&&) = delete;
	ResourceManager& operator=(ResourceManager&&) = delete;

	// リソースを1つ登録する
	void Register(SRC src, Resource::TYPE type, const std::string& path);

	// 登録されているリソースを探す(なければ nullptr)
	Resource* Find(SRC src) const;
};
