#pragma once
#include <string>
#include <vector>
#include <DxLib.h>

class StageDecoration
{
public:

	// コンストラクタ
	StageDecoration(void);

	// デストラクタ
	~StageDecoration(void);

	// JSONを読んで全部並べる
	void Load(const std::string& jsonPath);


	void LoadEnd(void);

	// 描画
	void Draw(void);

	// 解放
	void Release(void);

private:

	// 置くモデルの情報
	struct Instance
	{
		int modelId;
		VECTOR pos;
		float rotationY;
		float scale;
	};

	// 複製したモデルハンドルの一覧
	std::vector<Instance> instances_;

	// 取得したモデルを複製して置く
	void CreateInstance(const std::string& name, const VECTOR& pos, float rotationY, float scale);

};