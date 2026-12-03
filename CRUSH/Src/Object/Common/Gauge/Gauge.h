#pragma once
#include <functional>

// ゲージの設定
struct GaugeParam
{
	// 初期値
	float initValue = 0.0f;

	// 最大値
	float max = 100.0f;

	// 1フレームで増減する量
	float changePerFrame = 0.0f;

	// 値が変わってから増減が始まるまでの街フレーム数
	int waitFrameMax = 0;
};

class Gauge
{
public:

	// コンストラクタ
	Gauge(void);

	// デストラクタ
	~Gauge(void);

	// 初期化
	void Init(const GaugeParam& param);

	// 更新
	void Update(void);

	// 値を増やす
	void Add(float amount);

	// 値を減らす
	void Sub(float amount);

	// 最大値を変える
	void SetMax(float max);

	// 1フレームで増減する量を変える
	void SetChangePerFrame(float changePerFrame);

	// 今の値の取得
	float GetValue(void) const { return value_; }

	// 最大値の取得
	float GetMax(void) const { return max_; }

	// 今の値の割合（0.0～1.0）の取得
	float GetRate(void) const;

	// 満タンか
	bool IsFull(void) const { return value_ >= max_; }

	// 空か
	bool IsEmpty(void) const { return value_ <= 0.0f; }

	// 満タンになったときの通知先を登録
	void SetOnFull(std::function<void(void)> func) { onFull_ = func; }

	// 空になったときの通知先を登録
	void SetOnEmpty(std::function<void(void)> func) { onEmpty_ = func; }

private:

	// 今の値
	float value_;

	// 最大値
	float max_;

	// 1フレームで増減する量
	float changePerFrame_;

	// 値が変わってから変化が始まるまでの待ちフレーム
	int waitFrame_;

	// 待ち時間の最大フレーム
	int waitFrameMax_;

	// 満タンになったときの通知先
	std::function<void(void)> onFull_;

	// 空になったときの通知先
	std::function<void(void)> onEmpty_;

		// 値を変える共通処理（範囲に収めて、満タン・空になった瞬間だけ通知する）
	void ChangeValue(float newValue);

	// 0～最大値の範囲に収めた値を返す
	float ClampValue(float value) const;

	// 登録されていれば呼ぶ
	void Notify(const std::function<void(void)>& func) const;
};