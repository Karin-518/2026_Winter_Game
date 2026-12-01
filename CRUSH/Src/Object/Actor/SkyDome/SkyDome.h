#pragma once
#include <DxLib.h>

class SkyDome
{
public:

	// コンストラクタ
	SkyDome(void);

	// デストラクタ
	~SkyDome(void);

	// 初期化
	void Init(void);

	// ロード
	void Load(void);

	// ロード後
	void LoadEnd(void);

	// 更新
	void Update(void);

	// 描画
	void Draw(void);

	// 解放
	void Release(void);

private:

	// モデルID
	int modelId_;

	VECTOR pos_;

	VECTOR scales_;

	VECTOR angles_;
};