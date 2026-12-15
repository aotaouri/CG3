#pragma once
#include <cstdint>
#include "Object3dCommon.h"
#include "engine/math/MyMath.h" 
#include <d3d12.h>
#include <wrl.h>
#include <string>

class Object3dCommon;
class Model;

class Object3d
{
public:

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

	//初期化
	void Initialize(Object3dCommon* object3dCommon);

	// 更新
	void Update();

	// 描画
	void Draw();

	// setter
	void SetModel(Model* model) { this->model = model; }
	void SetModel(const std::string& filePath);
	void SetScale(const Vector3& scale) { transform.scale = scale; }
	void SetRotate(const Vector3& rotate) { transform.rotate = rotate; }
	void SetTranslate(const Vector3& translate) { transform.translate = translate; }

	// getter
	const Vector3& GetScale() const { return transform.scale; }
	const Vector3& GetRotate() const { return transform.rotate; }
	const Vector3& GetTranslate() const { return transform.translate; }

private:

	// 座標変換行列データ作成
	void CreateTransformationMatrixData();

	//平行光源データ作成
	void CreateDirectionalLightData();

	Object3dCommon* object3dCommon = nullptr;

	// このオブジェクトに結びつけられた3Dモデル(借りるだけ。new / deleteしない)
	Model* model = nullptr;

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