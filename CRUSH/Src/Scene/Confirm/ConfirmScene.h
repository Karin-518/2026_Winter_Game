#pragma once
#include <vector>
#include <array>
#include "../SceneBase.h"

class ConfirmScene : public SceneBase
{
public:

	// 選択項目の種類
	enum class MENU_TYPE
	{
		NONE = -1,
		YES,
		NO,
	};

	// 選択項目のデータ
	struct MenuData
	{
		MENU_TYPE menuType_;
		RECT rect_;
	};

	// 確認画像の枚数
	static constexpr int IMAGE_COUNT = 3;

	// コンストラクタ
	ConfirmScene(void);
	
	// デストラクタ
	~ConfirmScene(void) override;

	// 初期化
	void Init(void)	override;
	
	// 読み込み
	void Load(void)	override;
	
	// 読み込み後
	void LoadEnd(void) override;
	
	// 更新
	void Update(void) override;
	
	// 描画
	void Draw(void) override;
	
	// 解放
	void Release(void) override;

private:

	// 現在選択されている項目の番号
	int selectIndex_;

	// 選択項目ボタンの情報を格納
	std::vector<MenuData> menuButtons_;

	// 確認画像のハンドル
	std::array<int, IMAGE_COUNT> imageHandles_;

	// ボタンを追加
	void AddButton(MENU_TYPE type, const RECT& rect);

	// デバイスごとの選択
	void UpdateSelect(void);

	// 選択の変更（キーボード・パッド）
	void SelectByAction(void);

	// 選択の変更（マウス）
	void SelectByMouse(void);

	// 選択中の項目を実行
	void Decide(void);

	// キーボード・パッドで決定したか
	bool IsDecidedByAction(void);

	// マウスで決定したか
	bool IsDecidedByMouse(void);

	// 項目ごとの処理を実行
	void Execute(MENU_TYPE type);

	// マウスが動いたかどうか
	bool IsMouseMoved(void);

	// マウスが乗っているボタンの添え字を返す
	int FindHoveredButtonIndex(int mouseX, int mouseY) const;
};