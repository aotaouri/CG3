#pragma once
#include <cstdint>
#include <d3d12.h>
#include <wrl.h>

class DirectXCommon;

class SrvManager
{
public:

	// 最大SRV数(最大テクスチャ枚数)
	static const uint32_t kMaxSRVCount;

	//初期化
	void Initialize(DirectXCommon* dxCommon);

	// 描画前処理(1フレームにつき1度だけ呼ぶ)
	void PreDraw();

	// 確保(使うインデックスを1つ返す)
	uint32_t Allocate();

	// 確保可能か(上限に達していなければtrue)
	bool CanAllocate() const;

	// インデックスからハンドルを計算
	D3D12_CPU_DESCRIPTOR_HANDLE GetCPUDescriptorHandle(uint32_t index);
	D3D12_GPU_DESCRIPTOR_HANDLE GetGPUDescriptorHandle(uint32_t index);

	// SRV生成(テクスチャ用)
	void CreateSRVforTexture2D(uint32_t srvIndex, ID3D12Resource* pResource,
		DXGI_FORMAT format, UINT mipLevels);

	// SRV生成(Structured Buffer用)
	void CreateSRVforStructuredBuffer(uint32_t srvIndex, ID3D12Resource* pResource,
		UINT numElements, UINT structureByteStride);

	// ルートパラメータにSRVのデスクリプタテーブルをセット
	void SetGraphicsRootDescriptorTable(UINT rootParameterIndex, uint32_t srvIndex);

	// デスクリプタヒープを取得
	ID3D12DescriptorHeap* GetDescriptorHeap() const { return descriptorHeap.Get(); }

private:

	DirectXCommon* directXCommon = nullptr;

	// SRV用のデスクリプタサイズ
	uint32_t descriptorSize = 0;
	// SRV用デスクリプタヒープ
	Microsoft::WRL::ComPtr<ID3D12DescriptorHeap> descriptorHeap;


	// 次に使用するSRVインデックス
	uint32_t useIndex = 0;

};

