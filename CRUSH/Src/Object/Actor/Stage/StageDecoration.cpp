#include <map>
#include <fstream>
#include <json.hpp>
#include "../../../Resource/ResourceManager.h"
#include "../../../Common/Math/Math.h"

#include "StageDecoration.h"

static const std::map<std::string, ResourceManager::SRC> MODEL_NAME_TO_SRC =
{
	{ "Fern_A", ResourceManager::SRC::STAGE_FERN_A },
	{ "Fern_B", ResourceManager::SRC::STAGE_FERN_B },
	{ "Fern_C", ResourceManager::SRC::STAGE_FERN_C },
	{ "Flower_White_B", ResourceManager::SRC::STAGE_FLOWER_B },
	{ "Flower_White_C", ResourceManager::SRC::STAGE_FLOWER_C },
	{ "Flower_Yellow_G", ResourceManager::SRC::STAGE_FLOWER_G },
	{ "Grass_B", ResourceManager::SRC::STAGE_GRASS_B },
	{ "Grass_C", ResourceManager::SRC::STAGE_GRASS_C },
	{ "Grass_Tall", ResourceManager::SRC::STAGE_GRASS_TALL },
	{ "Ledge", ResourceManager::SRC::STAGE_LEDGE },
	{ "Log", ResourceManager::SRC::STAGE_LOG },
	{ "Rock_Small", ResourceManager::SRC::STAGE_ROCK_SMALL },
	{ "Rock_Large", ResourceManager::SRC::STAGE_ROCK_LARGE },
	{ "Tree_A", ResourceManager::SRC::STAGE_TREE_A },
	{ "Tree_B", ResourceManager::SRC::STAGE_TREE_B },
};

namespace
{
	// シェーダーファイル名
	const std::string PLANT_VS = "StaticMeshVS.vso";
	const std::string PLANT_PS = "ModelPS.pso";
}

StageDecoration::StageDecoration(void)
	:
	plantMaterial_(PLANT_VS, 0, PLANT_PS, 0),
	plantRenderer_(plantMaterial_)
{
}

StageDecoration::~StageDecoration(void)
{
}

void StageDecoration::Load(const std::string& jsonPath)
{
	// JSONファイルを開く
	std::ifstream ifs(jsonPath);

	if (!ifs) return;

	// JSONファイルを読み込む
	nlohmann::json stageData = nlohmann::json::parse(ifs);

	for (const auto& placeData : stageData["objects"])
	{
		// モデルの名前を取得
		const std::string name = placeData["model"].get<std::string>();
		
		// 座標を取得
		const VECTOR pos = VGet(
			placeData["position"]["x"].get<float>(),
			placeData["position"]["y"].get<float>(),
			placeData["position"]["z"].get<float>());

		// 回転のYを取得
		float rotY = placeData["rotationY"].get<float>();

		// 大きさを取得
		float scale = placeData["scale"].get<float>();

		CreateInstance(name, pos, rotY, scale);
	}
}

void StageDecoration::Draw(void)
{
	for (const auto& instance : instances_)
	{
		// 元のモデルを、この配置の位置に動かしてから描く
		MV1SetMatrix(instance.modelId, instance.matrix);
		plantRenderer_.Draw(instance.modelId);
	}
}

void StageDecoration::Release(void)
{
	instances_.clear();
}

void StageDecoration::CreateInstance(const std::string& name, const VECTOR& pos, float rotationY, float scale)
{
	// 対応するモデルを探す
	const auto srcEntry = MODEL_NAME_TO_SRC.find(name);

	// 表に無い名前なら、終了
	if (srcEntry == MODEL_NAME_TO_SRC.end()) return;

	// モデルを取得
	int modelId = ResourceManager::GetInstance()->Load(srcEntry->second).GetHandleId();

	// ハンドルがないなら、終了
	if (modelId == -1) return;

	// 大きさ・回転・位置の行列
	MATRIX scaleMatrix = MGetScale(VGet(scale, scale, scale));
	MATRIX rotMatrix = MGetRotY(static_cast<float>(Math::Deg2Rad(rotationY)));
	MATRIX translateMatrix = MGetTranslate(pos);

	// 大きさ → 回転 → 位置 の順にかける
	MATRIX placeMatrix = MMult(MMult(scaleMatrix, rotMatrix), translateMatrix);

	instances_.push_back({ modelId, placeMatrix});
}