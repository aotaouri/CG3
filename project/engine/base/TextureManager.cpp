#include "TextureManager.h"
#include "engine/base/DirectXCommon.h"
#include "engine/base/SrvManager.h"
#include <cassert>
#include <Windows.h>

namespace {
	std::wstring ToWString(const std::string& str)
	{
		if (str.empty()) {
			return std::wstring();
		}
		int size = MultiByteToWideChar(CP_UTF8, 0, str.data(), int(str.size()), nullptr, 0);
		std::wstring result(size, 0);
		MultiByteToWideChar(CP_UTF8, 0, str.data(), int(str.size()), result.data(), size);
		return result;
	}
}

TextureManager* TextureManager::instance = nullptr;

TextureManager* TextureManager::GetInstance()
{
	if (instance == nullptr) {
		instance = new TextureManager;
	}
	return instance;
}

void TextureManager::Finalize()
{
	delete instance;
	instance = nullptr;
}

void TextureManager::Initialize(DirectXCommon* dxCommon, SrvManager* srvManager)
{
	dxCommon_ = dxCommon;
	srvManager_ = srvManager;

	// SRVの数と同数
	textureDatas.reserve(SrvManager::kMaxSRVCount);
}

void TextureManager::LoadTexture(const std::string& filePath)
{
	// 読み込み済みテクスチャを検索
	if (textureDatas.contains(filePath)) {
		return;
	}

	// テクスチャ枚数上限チェック
	assert(srvManager_->CanAllocate());

	// テクスチャファイルを読んでプログラムで扱えるようにする
	DirectX::ScratchImage image{};
	std::wstring filePathW = ToWString(filePath);
	HRESULT hr = DirectX::LoadFromWICFile(filePathW.c_str(), DirectX::WIC_FLAGS_FORCE_SRGB, nullptr, image);
	assert(SUCCEEDED(hr));

	// MipMapの作成
	DirectX::ScratchImage mipImages{};
	hr = DirectX::GenerateMipMaps(image.GetImages(), image.GetImageCount(), image.GetMetadata(), DirectX::TEX_FILTER_SRGB, 0, mipImages);
	assert(SUCCEEDED(hr));

	// テクスチャデータを追加して書き込む
	TextureData& textureData = textureDatas[filePath];

	textureData.metadata = mipImages.GetMetadata();
	textureData.resource = dxCommon_->CreateTextureResource(textureData.metadata);

	// テクスチャデータ転送
	dxCommon_->UploadTextureData(textureData.resource, mipImages);

	// SRV確保
	textureData.srvIndex = srvManager_->Allocate();
	textureData.srvHandleCPU = srvManager_->GetCPUDescriptorHandle(textureData.srvIndex);
	textureData.srvHandleGPU = srvManager_->GetGPUDescriptorHandle(textureData.srvIndex);

	// SRV生成
	srvManager_->CreateSRVforTexture2D(textureData.srvIndex, textureData.resource.Get(),
		textureData.metadata.format, UINT(textureData.metadata.mipLevels));
}

const DirectX::TexMetadata& TextureManager::GetMetaData(const std::string& filePath)
{
	// 読み込み済みか確認(未読み込みなら停止)
	assert(textureDatas.contains(filePath));
	return textureDatas[filePath].metadata;
}

uint32_t TextureManager::GetSrvIndex(const std::string& filePath)
{
	assert(textureDatas.contains(filePath));
	return textureDatas[filePath].srvIndex;
}

D3D12_GPU_DESCRIPTOR_HANDLE TextureManager::GetSrvHandleGPU(const std::string& filePath)
{
	assert(textureDatas.contains(filePath));
	return textureDatas[filePath].srvHandleGPU;
}