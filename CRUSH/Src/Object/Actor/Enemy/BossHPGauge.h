#pragma once
#include "../../Common/Gauge/Gauge.h"

class BossHPGauge : public Gauge
{
public:

	// コンストラクタ
	BossHPGauge(void);

	// デストラクタ
	~BossHPGauge(void) override;

	// 初期化
	void Init(void) override;

	// 読み込み
	void Load(void) override;

	// 読み込み後
	void LoadEnd(void) override;

	// 描画
	void Draw(void) override;

	// 解放
	void Release(void) override;
};

