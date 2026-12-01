#pragma once
#include <string>
#include <vector>
#include <cstdint>
#include <d3d12.h>
#include <wrl.h>
#include "../../externals/DirectXTex/DirectXTex.h" 

class DirectXCommon;

class TextureManager
{
public:

	//シングルトンインスタンスの取得
	static TextureManager* GetInstance();

	//終了
	void Finalize();

	// 初期化
	void Initialize(DirectXCommon* dxCommon);

	void LoadTexture(const std::string& filePath);

	// SRVインデックスの開始番号
	static uint32_t kSRVIndexTop;

	// テクスチャ番号からGPUハンドルを取得
	D3D12_GPU_DESCRIPTOR_HANDLE GetSrvHandleGPU(uint32_t textureIndex);

	// ファイルパスからテクスチャ番号を取得
	uint32_t GetTextureIndexByFilePath(const std::string& filePath);

	// メタデータを取得
	const DirectX::TexMetadata& GetMetaData(uint32_t textureIndex);

private:

	// テクスチャ1枚分のデータ
	struct TextureData {
		std::string filePath;
		DirectX::TexMetadata metadata;
		Microsoft::WRL::ComPtr<ID3D12Resource> resource;
		D3D12_CPU_DESCRIPTOR_HANDLE srvHandleCPU;
		D3D12_GPU_DESCRIPTOR_HANDLE srvHandleGPU;
	};

	// テクスチャデータ
	std::vector<TextureData> textureDatas;

	DirectXCommon* dxCommon_ = nullptr;

	static TextureManager* instance;

	TextureManager() = default;
	~TextureManager() = default;
	TextureManager(TextureManager&) = delete;
	TextureManager& operator=(TextureManager&) = delete;
};

