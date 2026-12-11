#pragma once
#include <string>
#include <vector>
#include "Object3dCommon.h"
#include "engine/math/MyMath.h" 
#include <d3d12.h>
#include <wrl.h>

class Object3dCommon;

class Object3d
{
public:

	//頂点データ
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

	//座標変換行列データ
	struct TransformationMatrix
	{
		Matrix4x4 WVP;
		Matrix4x4 World;
		Matrix4x4 WorldInverseTranspose;

	};

	//平行光源データ
	struct DirectionalLight
	{
		Vector4 color;
		Vector3 direction;
		float intensity;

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


	//初期化
	void Initialize(Object3dCommon* object3dCommon);

	// 更新
	void Update();

	// 描画
	void Draw();

private:

	// 頂点データ作成
	void CreateVertexData();

	// マテリアルデータ作成
	void CreateMaterialData();

	// 座標変換行列データ作成
	void CreateTransformationMatrixData();

	//平行光源データ作成
	void CreateDirectionalLightData();

	// Objファイルのデータ
	ModelData modelData;

	Object3dCommon* object3dCommon = nullptr;

	// バッファリソース
	Microsoft::WRL::ComPtr<ID3D12Resource> vertexResource;
	// バッファリソース内のデータを指すポインタ
	VertexData* vertexData = nullptr;
	// バッファリソースの使い道を補足するバッファビュー
	D3D12_VERTEX_BUFFER_VIEW vertexBufferView{};

	// マテリアルリソース(ConstantBuffer)
	Microsoft::WRL::ComPtr<ID3D12Resource> materialResource;
	// バッファリソース内のデータを指すポインタ
	Material* materialData = nullptr;

	// 座標変換行列リソース(ConstantBuffer)
	Microsoft::WRL::ComPtr<ID3D12Resource> transformationMatrixResource;
	// バッファリソース内のデータを指すポインタ
	TransformationMatrix* transformationMatrixData = nullptr;

	// 平行光源リソース(ConstantBuffer)
	Microsoft::WRL::ComPtr<ID3D12Resource> directionalLightResource;
	// バッファリソース内のデータを指すポインタ
	DirectionalLight* directionalLightData = nullptr;

	// オブジェクトのTransform(スケール、回転、平行移動)
	Transform transform;
	// カメラのTransform
	Transform cameraTransform;

};

