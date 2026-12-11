#pragma once
#include <string>
#include <vector>
#include <DxLib.h>
#include "../../../Renderer/ModelMaterial.h"
#include "../../../Renderer/ModelRenderer.h"

class StageDecoration
{
public:

	// コンストラクタ
	StageDecoration(void);

	// デストラクタ
	~StageDecoration(void);

	// JSONを読んで全部並べる
	void Load(const std::string& jsonPath);

	// 描画
	void Draw(void);

	// 解放
	void Release(void);

private:

	// 置くモデルの情報
	struct Instance
	{
		int modelId;
		MATRIX matrix;
	};

	// 複製したモデルハンドルの一覧
	std::vector<Instance> instances_;

	// マテリアル
	ModelMaterial plantMaterial_;

	// レンダラー
	ModelRenderer plantRenderer_;

	// 取得したモデルを複製して置く
	void CreateInstance(const std::string& name, const VECTOR& pos, float rotationY, float scale);

};