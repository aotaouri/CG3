#pragma once
#include <map>
#include <memory>
#include <string>
#include "Model.h"
#include "ModelCommon.h"

class DirectXCommon;

// 3Dモデルマネージャ(シングルトン)
class ModelManager
{
public:

	// シングルトンインスタンスの取得
	static ModelManager* GetInstance();

	// 終了
	void Finalize();

	// 初期化
	void Initialize(DirectXCommon* dxCommon);

	void LoadModel(const std::string& filePath);

	Model* FindModel(const std::string& filePath);

private:

	static ModelManager* instance;

	ModelManager() = default;
	~ModelManager() = default;
	ModelManager(ModelManager&) = delete;
	ModelManager& operator=(ModelManager&) = delete;

	// モデル共通部(ModelManagerが所有・管理する)
	ModelCommon* modelCommon = nullptr;

	// モデルデータ
	std::map<std::string, std::unique_ptr<Model>> models;

};