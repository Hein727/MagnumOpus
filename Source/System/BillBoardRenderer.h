#pragma once
#include <DirectXMath.h>
#include <d3d11.h>
#include <wrl/client.h>
#include "../System/GameContext.h"

class BillBoardRenderer
{
public:
	BillBoardRenderer(GameContext& gameContext);
	~BillBoardRenderer() = default;

	void RenderBillboard(const DirectX::XMFLOAT3& position, float size, const DirectX::XMFLOAT4& color, float elapsedTime);

private:

	Microsoft::WRL::ComPtr<ID3D11Buffer> vertexBuffer;
	Microsoft::WRL::ComPtr<ID3D11Buffer> indexBuffer;
	Microsoft::WRL::ComPtr<ID3D11Buffer> constantBuffer;
	Microsoft::WRL::ComPtr<ID3D11InputLayout> inputLayout;
	Microsoft::WRL::ComPtr<ID3D11VertexShader> vertexShader;
	Microsoft::WRL::ComPtr<ID3D11PixelShader> pixelShader;

	struct BillBoardBuffer
	{
		DirectX::XMFLOAT3 position;
		float size;
		DirectX::XMFLOAT4 color;
	};

	struct CameraDirectionBuffer
	{
		DirectX::XMFLOAT4 cameraRight;
		DirectX::XMFLOAT4 cameraUp;
	};

	GameContext& gameContext;
};