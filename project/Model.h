#pragma once
#include <string>
#include <vector>
#include <cstdint>
#include <d3d12.h>
#include <wrl.h>
#include "ModelCommon.h"
#include "engine/math/MyMath.h"

class Model
{
public: // メンバ関数

	// 頂点データ
	struct VertexData
	{
		Vector4 position;
		Vector2 texcoord;
		Vector3 normal;
	};

	// マテリアルデータ(ConstantBuffer用)
	struct Material
	{
		Vector4 color;
		int32_t enableLighting;
		float padding[3];
		Matrix4x4 uvTransform;
	};

	// マテリアルデータ
	struct MaterialData
	{
		std::string textureFilePath;
		uint32_t textureIndex = 0;
	};

	// モデルデータ
	struct ModelData
	{
		std::vector<VertexData> vertices;
		MaterialData material;
	};

	// .mtlファイルの読み取り
	static MaterialData LoadMaterialTemplateFile(
		const std::string& directoryPath,
		const std::string& filename);

	// .objファイルの読み取り
	static ModelData LoadObjFile(
		const std::string& directoryPath,
		const std::string& filename);

	// 初期化
	void Initialize(ModelCommon* modelCommon, const std::string& directorypath, const std::string& filename);

	// 描画
	void Draw();


private:

	// 頂点データ作成
	void CreateVertexData();

	// マテリアルデータ作成
	void CreateMaterialData();

	// ModelCommonのポインタ(借りるだけ。new / deleteしない)
	ModelCommon* modelCommon_ = nullptr;

	// Objファイルのデータ
	ModelData modelData;

	// 頂点リソース(VertexResource)
	Microsoft::WRL::ComPtr<ID3D12Resource> vertexResource;
	// VertexBufferView
	D3D12_VERTEX_BUFFER_VIEW vertexBufferView{};
	// VertexResourceにデータを書き込むためのポインタ
	VertexData* vertexData = nullptr;

	// マテリアルリソース(ConstantBuffer)
	Microsoft::WRL::ComPtr<ID3D12Resource> materialResource;
	// マテリアルリソースにデータを書き込むためのポインタ
	Material* materialData = nullptr;

};