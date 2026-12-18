#pragma once
#include "../SceneBase.h"

class GameOver : public SceneBase
{
public:

	// コンストラクタ
	GameOver(void);

	// デストラクタ
	~GameOver(void) override;

	// 初期化
	void Init(void) override;

	// 読み込み
	void Load(void) override;
	
	// 読み込み後の処理
	void LoadEnd(void) override;
	
	// 更新
	void Update(void) override;
	
	// 描画
	void Draw(void) override;
	
	// 解放
	void Release(void) override;

private:

	// ゲームバーのロゴ画像ハンドル
	int handle_;

	// アルファ値
	float alpha_;

	// 値が増幅しているか
	bool isIncreasing_;

	int pressKeyImg_;
	int pressPadImg_;

	int gameOverImg_;
};