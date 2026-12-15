#pragma once


#ifdef USE_IMGUI
#include "externals/imgui/imgui.h"
#include "externals/imgui/imgui_impl_dx12.h"
#include "externals/imgui/imgui_impl_win32.h"
#endif

class WinApp;
class DirectXCommon;
class SrvManager;

class ImGuiManager
{
public:

	void Initialize(WinApp* winApp, DirectXCommon* dxCommon, SrvManager* srvManager);

	void Finalize();

	void Begin();

	void End();

	void Draw();


private:

	// DirectXCommon（Drawでコマンドリストを取得するため）
	DirectXCommon* dxCommon_ = nullptr;

	// SrvManager（Drawでデスクリプタヒープを取得するため）
	SrvManager* srvManager_ = nullptr;

};