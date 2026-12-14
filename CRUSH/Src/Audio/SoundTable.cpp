#include "SoundTable.h"

// サウンドID から サウンドパスを取得

// システム用
namespace SoundTable_System 
{
	const std::unordered_map<SOUND_ID, SoundData> Table =
	{
		{ SOUND_ID::TITLE_PUSH_BUTTON, { "Data/Audio/SE/System/TITLE_PUSH_BUTTON.mp3", 100} },
		{ SOUND_ID::SYS_BUTTON_DECIDE, { "Data/Audio/SE/System/SYS_BUTTON_DECIDE.mp3", 100} },
		{ SOUND_ID::SYS_BUTTON_CANCEL, { "Data/Audio/SE/System/SYS_BUTTON_CANCEL.mp3", 100} },
		{ SOUND_ID::SYS_SELECT, { "Data/Audio/SE/System/SYS_SELECT.mp3", 100} },
	};
}

// タイトル画面用
namespace SoundTable_Title
{
	const std::unordered_map<SOUND_ID, SoundData> Table =
	{
		// タイトルBGM
		{ SOUND_ID::BGM_TITLE, { "Data/Audio/BGM/Title/BGM_TITLE.mp3", 150} },
	};
}

// ゲーム画面用
namespace SoundTable_Game 
{
	const std::unordered_map<SOUND_ID, SoundData> Table =
	{
		// ゲームシーンBGM
		{ SOUND_ID::BGM_BATTLE, { "Data/Audio/BGM/Game/BGM_BATTLE.mp3", 150} },

		// プレイヤー音
		{ SOUND_ID::SE_PLAYER_MOVE, { "Data/Audio/SE/Player/SE_PLAYER_MOVE.mp3", 150} },
		{ SOUND_ID::SE_PLAYER_SWING_1, { "Data/Audio/SE/Player/SE_PLAYER_SWING_1.mp3", 150} },
		{ SOUND_ID::SE_PLAYER_SWING_2, { "Data/Audio/SE/Player/SE_PLAYER_SWING_2.mp3", 150} },
		{ SOUND_ID::SE_PLAYER_DAMAGE, { "Data/Audio/SE/Player/SE_PLAYER_DAMAGE.mp3", 150} },
		{ SOUND_ID::SE_PLAYER_DODGE, { "Data/Audio/SE/Player/SE_PLAYER_DODGE.mp3", 100} },
		{ SOUND_ID::SE_PLAYER_LOCK_ON, { "Data/Audio/SE/Player/SE_PLAYER_LOCK_ON.mp3", 150} },
		{ SOUND_ID::SE_PLAYER_CAMERA_RESET, { "Data/Audio/SE/Player/SE_PLAYER_CAMERA_RESET.mp3", 100} },
		{ SOUND_ID::SE_PLAYER_GROUND_IMPACT, { "Data/Audio/SE/Player/SE_PLAYER_GROUND_IMPACT.mp3", 100} },

		// 敵音
		{ SOUND_ID::SE_BOSS_ROAR, { "Data/Audio/SE/Boss/SE_BOSS_ROAR.mp3", 150} },
		{ SOUND_ID::SE_BOSS_BITE_SIGN, { "Data/Audio/SE/Boss/SE_BOSS_BITE_SIGN.mp3", 200} },
		{ SOUND_ID::SE_BOSS_BITE, { "Data/Audio/SE/Boss/SE_BOSS_BITE.mp3", 220} },
		{ SOUND_ID::SE_BOSS_RUSH_SIGN, { "Data/Audio/SE/Boss/SE_BOSS_RUSH_SIGN.mp3", 150} },
		{ SOUND_ID::SE_BOSS_RUSH, { "Data/Audio/SE/Boss/SE_BOSS_RUSH.mp3", 150} },
		{ SOUND_ID::SE_BOSS_FIREBALL_SIGN, { "Data/Audio/SE/Boss/SE_BOSS_FIREBALL_SIGN.mp3", 120} },
		{ SOUND_ID::SE_BOSS_FLYFIRE_SIGN, { "Data/Audio/SE/Boss/SE_BOSS_FLYFIRE_SIGN.mp3", 200} },
		{ SOUND_ID::SE_BOSS_BREATH, { "Data/Audio/SE/Boss/SE_BOSS_BREATH.mp3", 200} },
		{ SOUND_ID::SE_BOSS_TAILSWIPE_SIGN, { "Data/Audio/SE/Boss/SE_BOSS_TAILSWIPE_SIGN.mp3", 200} },
		{ SOUND_ID::SE_BOSS_TAILSWIPE, { "Data/Audio/SE/Boss/SE_BOSS_TAILSWIPE.mp3", 150} },
		{ SOUND_ID::SE_BOSS_EXPLOSION, { "Data/Audio/SE/Boss/SE_BOSS_EXPLOSION.mp3", 150} },
		{ SOUND_ID::SE_BOSS_DAMAGE, { "Data/Audio/SE/Boss/SE_BOSS_DAMAGE.mp3", 250} },
		{ SOUND_ID::SE_BOSS_DEAD, { "Data/Audio/SE/Boss/SE_BOSS_DEAD.mp3", 200} },
		{ SOUND_ID::SE_BOSS_LAND, { "Data/Audio/SE/Boss/SE_BOSS_LAND.mp3", 200} },

	};
}

// ゲームオーバー画面用
namespace SoundTable_GameOver
{
	const std::unordered_map<SOUND_ID, SoundData> Table =
	{
		// ゲームオーバーBGM
		{ SOUND_ID::BGM_GAMEOVER, { "Data/Audio/BGM/GameOver/BGM_GAMEOVER.mp3", 150} },
	};
}

// ゲームクリア画面用
namespace SoundTable_GameClear
{
	const std::unordered_map<SOUND_ID, SoundData> Table =
	{
		// ゲームクリアBGM
		{ SOUND_ID::BGM_GAMECLEAR, { "Data/Audio/BGM/GameClear/BGM_GAMECLEAR.mp3", 150} },
	};
}