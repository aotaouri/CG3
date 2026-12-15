#pragma once
#include <d3d12.h>
#include <dxgi1_6.h>
#include <wrl.h>
#include <dxcapi.h>
#include <cstdint>
#include <string>
#include <chrono>
#include <iterator>  

#include "externals/DirectXTex/DirectXTex.h" 


class WinApp;

class DirectXCommon
{
public:
    void Initialize(WinApp* winApp);

    // ゲッター群
    ID3D12Device* GetDevice() const { return device_.Get(); }
    ID3D12GraphicsCommandList* GetCommandList() const { return commandList_.Get(); }
    ID3D12DescriptorHeap* GetSrvDescriptorHeap() const { return srvDescriptorHeap_.Get(); }

    //描画前処理
    void PreDraw();

    //描画後処理
    void PostDraw();

    //シェーダーのコンパイル
    Microsoft::WRL::ComPtr<IDxcBlob> CompileShader(const std::wstring& filePath, const wchar_t* profile);

    //バッファーリソースの生成
    Microsoft::WRL::ComPtr<ID3D12Resource> CreateBufferResource(size_t sizeBytes);

    //テクスチャリソースの生成
    Microsoft::WRL::ComPtr<ID3D12Resource> CreateTextureResource(const DirectX::TexMetadata& metadata);

    //テクスチャデータの転送
    void UploadTextureData(const Microsoft::WRL::ComPtr<ID3D12Resource>& texture, const DirectX::ScratchImage& mipImages);

    //テクスチャファイルの読み込み
    static DirectX::ScratchImage LoadTexture(const std::string& filePath);

    static const uint32_t kMaxSRVCount;

    // デスクリプタヒープの生成
    Microsoft::WRL::ComPtr<ID3D12DescriptorHeap> CreateDescriptorHeap(
        D3D12_DESCRIPTOR_HEAP_TYPE heapType, UINT numDescriptors, bool shaderVisible);

    // public のゲッター群に追加
    ID3D12CommandQueue* GetCommandQueue() const { return commandQueue_.Get(); }
    // スワップチェーンリソースの数を取得
    size_t GetSwapChainResourcesNum() const { return std::size(swapChainResources_); }

private:
    // 初期化のサブ関数群
    void InitializeDevice();
    void InitializeCommand();
    void InitializeSwapChain();
    void InitializeDepthBuffer();
    void InitializeDescriptorHeaps();
    void InitializeRenderTargets();
    void InitializeDepthStencilView();
    void InitializeFence();
    void InitializeViewport();
    void InitializeScissorRect();
    void InitializeDXCCompiler();
    void InitializeImGui();

    //FPS固定初期化
    void InitializeFixFPS();
    //FPS固定更新
    void UpdateFixFPS();

private:
    WinApp* winApp_ = nullptr;

    // Direct3D12 / DXGI 関連オブジェクト
    Microsoft::WRL::ComPtr<IDXGIFactory7> dxgiFactory_;
    Microsoft::WRL::ComPtr<IDXGIAdapter4> useAdapter_;
    Microsoft::WRL::ComPtr<ID3D12Device> device_;

    Microsoft::WRL::ComPtr<ID3D12CommandQueue> commandQueue_;
    Microsoft::WRL::ComPtr<ID3D12CommandAllocator> commandAllocator_;
    Microsoft::WRL::ComPtr<ID3D12GraphicsCommandList> commandList_;

    Microsoft::WRL::ComPtr<IDXGISwapChain4> swapChain_;
    Microsoft::WRL::ComPtr<ID3D12Resource> swapChainResources_[2];

    Microsoft::WRL::ComPtr<ID3D12Resource> depthStencilResource_;

    // ディスクリプタヒープ
    Microsoft::WRL::ComPtr<ID3D12DescriptorHeap> rtvDescriptorHeap_;
    Microsoft::WRL::ComPtr<ID3D12DescriptorHeap> srvDescriptorHeap_;
    Microsoft::WRL::ComPtr<ID3D12DescriptorHeap> dsvDescriptorHeap_;

    D3D12_CPU_DESCRIPTOR_HANDLE rtvHandles_[2]{};

    // フェンス
    Microsoft::WRL::ComPtr<ID3D12Fence> fence_;
    uint64_t fenceValue_ = 0;
    HANDLE fenceEvent_ = nullptr;

    // ビューポートとシザー矩形
    D3D12_VIEWPORT viewport_{};
    D3D12_RECT scissorRect_{};

    // DXC
    Microsoft::WRL::ComPtr<IDxcUtils> dxcUtils_;
    Microsoft::WRL::ComPtr<IDxcCompiler3> dxcCompiler_;
    Microsoft::WRL::ComPtr<IDxcIncludeHandler> includeHandler_;

    //記録時間(FPS固定用)
    std::chrono::steady_clock::time_point reference_;

};