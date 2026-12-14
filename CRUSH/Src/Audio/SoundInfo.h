#pragma once
#include <string>

// サウンドID
enum class SOUND_ID
{
	NON = -1,

	// システム系
	TITLE_PUSH_BUTTON,
	SYS_BUTTON_DECIDE,
	SYS_BUTTON_CANCEL,
	SYS_SELECT,

	// BGM系
	BGM_TITLE,
	BGM_BATTLE,
	BGM_GAMEOVER,
	BGM_GAMECLEAR,

	// プレイヤー系
	SE_PLAYER_MOVE,
	SE_PLAYER_SWING_1,
	SE_PLAYER_SWING_2,
	SE_PLAYER_DAMAGE,
	SE_PLAYER_DODGE,
	SE_PLAYER_LOCK_ON,
	SE_PLAYER_CAMERA_RESET,
	SE_PLAYER_GROUND_IMPACT,

	// 敵系
	SE_BOSS_ROAR,
	SE_BOSS_MOVE,
	SE_BOSS_BITE_SIGN,
	SE_BOSS_BITE,
	SE_BOSS_RUSH_SIGN,
	SE_BOSS_RUSH,
	SE_BOSS_FIREBALL_SIGN,
	SE_BOSS_FLYFIRE_SIGN,
	SE_BOSS_BREATH,
	SE_BOSS_TAILSWIPE_SIGN,
	SE_BOSS_TAILSWIPE,
	SE_BOSS_EXPLOSION,
	SE_BOSS_DAMAGE,
	SE_BOSS_DEAD,
	SE_BOSS_LAND,
};

// 読み込むシーン
enum class LoadScene
{
	SYSTEM,		// システム
	TITLE,		// タイトル
	GAME,		// ゲーム
	GAMEOVER,	// ゲームオーバー
	GAMECLEAR,	// ゲームクリア
};

// サウンド属性
struct SoundData
{
	std::string path;	// サウンドのパス
	int volume;			// 音量（0～255）
};

// サウンドの情報
struct SoundResource
{
	int handle;
	int volume;
};
