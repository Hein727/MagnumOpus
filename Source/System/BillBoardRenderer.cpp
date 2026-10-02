#include "BillBoardRenderer.h"
#include "Misc.h"

BillBoardRenderer::BillBoardRenderer(GameContext& gameContext) : gameContext(gameContext)
{
	HRESULT hr{ S_OK };	

	const auto& device = gameContext.graphics.GetDevice();

	D3D11_BUFFER_DESC bufferDesc{};	

	bufferDesc.Usage = D3D11_USAGE_DEFAULT;
	bufferDesc.ByteWidth = sizeof(BillBoardBuffer);
	bufferDesc.BindFlags = D3D11_BIND_VERTEX_BUFFER;
	bufferDesc.CPUAccessFlags = 0;
	bufferDesc.MiscFlags = 0;
	bufferDesc.StructureByteStride = 0;

	hr = device->CreateBuffer(&bufferDesc, nullptr, vertexBuffer.GetAddressOf());
	_ASSERT_EXPR(SUCCEEDED(hr), trace_back(hr));

	bufferDesc.ByteWidth = sizeof(CameraDirectionBuffer);
	bufferDesc.BindFlags = D3D11_BIND_CONSTANT_BUFFER;

	hr = device->CreateBuffer(&bufferDesc, nullptr, constantBuffer.GetAddressOf());	
	_ASSERT_EXPR(SUCCEEDED(hr), trace_back(hr));
}