#pragma once
#include <d3d12.h>
#include <wrl.h>
#include "engine/base/DirectXCommon.h" 

class DirectXCommon;

class Object3dCommon
{
public:

	// 初期化
	void Initialize(DirectXCommon* dxCommon);

	// 共通描画設定
	void CommonDrawSettings();

	// getter
	DirectXCommon* GetDxCommon() const { return dxCommon_; }

private:

	// ルートシグネチャの作成
	void CreateRootSignature();
	// グラフィックスパイプラインの生成
	void CreateGraphicsPipeline();

	// DirectXCommonは借りているだけ。new / deleteしない
	DirectXCommon* dxCommon_ = nullptr;

	// ルートシグネチャ
	Microsoft::WRL::ComPtr<ID3D12RootSignature> rootSignature_;
	// グラフィックスパイプラインステート
	Microsoft::WRL::ComPtr<ID3D12PipelineState> graphicsPipelineState_;



};

