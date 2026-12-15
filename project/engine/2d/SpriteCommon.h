#pragma once
#include <d3d12.h>
#include <wrl.h>

class DirectXCommon;

class SrvManager;

class SpriteCommon
{
public:

	void Initialize(DirectXCommon* dxCommon, SrvManager* srvManager);

	// 共通描画設定
	void CommonDrawSettings();

	DirectXCommon* GetDxCommon() const { return dxCommon_; }

private:

	// ルートシグネチャの作成
	void CreateRootSignature();
	// グラフィックスパイプラインの生成
	void CreateGraphicsPipeline();

	// 借りてくるだけ。new / delete しない(所有者は main)
	DirectXCommon* dxCommon_ = nullptr;

	SrvManager* srvManager_ = nullptr;

	// ルートシグネチャ
	Microsoft::WRL::ComPtr<ID3D12RootSignature> rootSignature_;
	// グラフィックスパイプラインステート
	Microsoft::WRL::ComPtr<ID3D12PipelineState> graphicsPipelineState_;
};

