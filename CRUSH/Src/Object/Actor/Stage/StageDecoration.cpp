#include <map>
#include <fstream>
#include <json.hpp>
#include "../../../Resource/ResourceManager.h"
#include "../../../Common/Math/Math.h"

#include "StageDecoration.h"

static const std::map<std::string, ResourceManager::SRC> MODEL_NAME_TO_SRC =
{
	{ "Pine_Green", ResourceManager::SRC::STAGE_PINE_GREEN },
	{ "Pine_Dead", ResourceManager::SRC::STAGE_PINE_DEAD },
	{ "Grass", ResourceManager::SRC::STAGE_GRASS },
};

StageDecoration::StageDecoration(void)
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

void StageDecoration::LoadEnd(void)
{
	for (const auto& instance : instances_)
	{
		// 位置、回転、大きさを設定
		MV1SetPosition(instance.modelId, instance.pos);

		MV1SetRotationXYZ(instance.modelId, {
			0.0f,
			static_cast<float>(Math::Deg2Rad(instance.rotationY)),
			0.0f });
		MV1SetScale(instance.modelId, { instance.scale, instance.scale, instance.scale });
	}
}

void StageDecoration::Draw(void)
{
	for (const auto& instance : instances_)
	{
		MV1DrawModel(instance.modelId);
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
	int modelId = ResourceManager::GetInstance()->LoadModelDuplicate(srcEntry->second);

	// ハンドルがないなら、終了
	if (modelId == -1) return;

	// 位置、回転、大きさを設定
	MV1SetPosition(modelId, pos);

	MV1SetRotationXYZ(modelId, {
		0.0f,
		static_cast<float>(Math::Deg2Rad(rotationY)),
		0.0f });
	MV1SetScale(modelId, { scale, scale, scale });

	instances_.push_back({ modelId, pos, rotationY, scale});
}