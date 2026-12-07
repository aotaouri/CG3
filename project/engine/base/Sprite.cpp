#include "Sprite.h"
#include "SpriteCommon.h"
#include "DirectXCommon.h"  
#include "WinApp.h"
#include "TextureManager.h"
#include "../math/MyMath.h"

void Sprite::Initialize(SpriteCommon* spriteCommon, std::string textureFilePath)
{
	// 引数で受け取ってメンバ変数に記録する
	this->spriteCommon = spriteCommon;

	// 頂点データ作成
	CreateVertexData();

	// マテリアルデータ作成
	CreateMaterialData();

	// 座標変換行列データ作成
	CreateTransformationMatrixData();

	// ファイルパスからテクスチャ番号を検索して記録しておく
	textureIndex = TextureManager::GetInstance()->GetTextureIndexByFilePath(textureFilePath);

	// 画像サイズに合わせる
	AdjustTextureSize();
}

void Sprite::Update()
{

	float left = 0.0f - anchorPoint.x;
	float right = 1.0f - anchorPoint.x;
	float top = 0.0f - anchorPoint.y;
	float bottom = 1.0f - anchorPoint.y;

	// 左右反転
	if (isFlipX_) {
		left = -left;
		right = -right;
	}
	// 上下反転
	if (isFlipY_) {
		top = -top;
		bottom = -bottom;
	}

	const DirectX::TexMetadata& metadata =
		TextureManager::GetInstance()->GetMetaData(textureIndex);
	float tex_left = textureLeftTop.x / metadata.width;
	float tex_right = (textureLeftTop.x + textureSize.x) / metadata.width;
	float tex_top = textureLeftTop.y / metadata.height;
	float tex_bottom = (textureLeftTop.y + textureSize.y) / metadata.height;

	// 頂点リソースにデータを書き込む(4点分)
	// 左下
	vertexData[0].position = { left, bottom, 0.0f, 1.0f };
	vertexData[0].texcoord = { tex_left, tex_bottom };
	vertexData[0].normal = { 0.0f, 0.0f, -1.0f };
	// 左上
	vertexData[1].position = { left, top, 0.0f, 1.0f };
	vertexData[1].texcoord = { tex_left, tex_top };
	vertexData[1].normal = { 0.0f, 0.0f, -1.0f };
	// 右下
	vertexData[2].position = { right, bottom, 0.0f, 1.0f };
	vertexData[2].texcoord = { tex_right, tex_bottom };
	vertexData[2].normal = { 0.0f, 0.0f, -1.0f };
	// 右上
	vertexData[3].position = { right, top, 0.0f, 1.0f };
	vertexData[3].texcoord = { tex_right, tex_top };
	vertexData[3].normal = { 0.0f, 0.0f, -1.0f };

	// インデックスリソースにデータを書き込む(6個分)
	indexData[0] = 0; indexData[1] = 1; indexData[2] = 2;
	indexData[3] = 1; indexData[4] = 3; indexData[5] = 2;

	// Transform情報を作る(Transform構造体はmain.cpp側にあるので、同じ内容をVector3で持つ)
	Vector3 scale{ size.x, size.y, 1.0f };
	Vector3 rotate{ 0.0f, 0.0f, rotation };
	Vector3 translate{ position.x, position.y, 0.0f };

	// TransformからWorldMatrixを作る
	Matrix4x4 worldMatrix = MakeAffineMatrix(scale, rotate, translate);
	// ViewMatrixを作って単位行列を代入
	Matrix4x4 viewMatrix = MakeIdentityMatrix();
	// ProjectionMatrixを作って並行投影行列を書き込む
	Matrix4x4 projectionMatrix = OrthographicMatrix(
		0.0f, float(WinApp::kClientWidth), float(WinApp::kClientHeight), 0.0f, 0.0f, 100.0f);

	transformationMatrixData->WVP = Multiply(worldMatrix, Multiply(viewMatrix, projectionMatrix));
	transformationMatrixData->World = worldMatrix;
}

void Sprite::Draw()
{
	DirectXCommon* dxCommon = spriteCommon->GetDxCommon();
	ID3D12GraphicsCommandList* commandList = dxCommon->GetCommandList();

	// VertexBufferViewを設定
	commandList->IASetVertexBuffers(0, 1, &vertexBufferView);
	// IndexBufferViewを設定
	commandList->IASetIndexBuffer(&indexBufferView);

	// マテリアルCBufferの場所を設定
	commandList->SetGraphicsRootConstantBufferView(0, materialResource->GetGPUVirtualAddress());
	// 座標変換行列CBufferの場所を設定
	commandList->SetGraphicsRootConstantBufferView(1, transformationMatrixResource->GetGPUVirtualAddress());

	commandList->SetGraphicsRootDescriptorTable(2, TextureManager::GetInstance()->GetSrvHandleGPU(textureIndex));

	// 描画!(DrawCall/ドローコール)
	//commandList->DrawIndexedInstanced(6, 1, 0, 0, 0);
}

void Sprite::CreateVertexData()
{
	DirectXCommon* dxCommon = spriteCommon->GetDxCommon();

	// VertexResourceを作る(4頂点分)
	vertexResource = dxCommon->CreateBufferResource(sizeof(VertexData) * 4);
	// IndexResourceを作る(6インデックス分)
	indexResource = dxCommon->CreateBufferResource(sizeof(uint32_t) * 6);

	// VertexBufferViewを作成する(値を設定するだけ)
	vertexBufferView.BufferLocation = vertexResource->GetGPUVirtualAddress();
	vertexBufferView.SizeInBytes = sizeof(VertexData) * 4;
	vertexBufferView.StrideInBytes = sizeof(VertexData);

	// IndexBufferViewを作成する(値を設定するだけ)
	indexBufferView.BufferLocation = indexResource->GetGPUVirtualAddress();
	indexBufferView.SizeInBytes = sizeof(uint32_t) * 6;
	indexBufferView.Format = DXGI_FORMAT_R32_UINT;

	// VertexResourceにデータを書き込むためのアドレスを取得してvertexDataに割り当てる
	vertexResource->Map(0, nullptr, reinterpret_cast<void**>(&vertexData));
	// IndexResourceにデータを書き込むためのアドレスを取得してindexDataに割り当てる
	indexResource->Map(0, nullptr, reinterpret_cast<void**>(&indexData));
}

void Sprite::CreateMaterialData()
{
	DirectXCommon* dxCommon = spriteCommon->GetDxCommon();

	// マテリアルリソースを作る
	materialResource = dxCommon->CreateBufferResource(sizeof(Material));

	// マテリアルリソースにデータを書き込むためのアドレスを取得してmaterialDataに割り当てる
	materialResource->Map(0, nullptr, reinterpret_cast<void**>(&materialData));

	// マテリアルデータの初期値を書き込む
	materialData->color = Vector4(1.0f, 1.0f, 1.0f, 1.0f);
	materialData->enableLighting = false;
	materialData->uvTransform = MakeIdentityMatrix();
}

void Sprite::CreateTransformationMatrixData()
{
	DirectXCommon* dxCommon = spriteCommon->GetDxCommon();

	// 座標変換行列リソースを作る
	transformationMatrixResource = dxCommon->CreateBufferResource(sizeof(TransformationMatrix));

	// 座標変換行列リソースにデータを書き込むためのアドレスを取得してtransformationMatrixDataに割り当てる
	transformationMatrixResource->Map(0, nullptr, reinterpret_cast<void**>(&transformationMatrixData));

	// 単位行列を書きこんでおく
	transformationMatrixData->WVP = MakeIdentityMatrix();
	transformationMatrixData->World = MakeIdentityMatrix();
}

void Sprite::AdjustTextureSize()
{
	// テクスチャメタデータを取得
	const DirectX::TexMetadata& metadata =
		TextureManager::GetInstance()->GetMetaData(textureIndex);

	textureSize.x = static_cast<float>(metadata.width);
	textureSize.y = static_cast<float>(metadata.height);
	// 画像サイズをテクスチャサイズに合わせる
	size = textureSize;
}