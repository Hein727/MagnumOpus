#pragma once
#include "../System/GameContext.h"
#include <d3d11.h>
#include <DirectXMath.h>
#include <wrl.h>

enum ColliderType
{
	NONE = 0,
	BOX = 1,
	SPHERE = 2,
	CAPSULE = 3,
	ORIENTED_BOX = 4,
};

struct ColliderData
{
public:

	struct ConstantBufferData
	{
		DirectX::XMFLOAT4X4 worldMatrix;
		DirectX::XMFLOAT4 color;
		DirectX::XMFLOAT3 extents;
		float radius;
		float halfCyl;
		int type; // 1 box, 2 sphere, 3 capsule
		DirectX::XMFLOAT2 padding;
	};
	ConstantBufferData constantBufferData;
	DirectX::XMFLOAT4X4 worldMatrix{ 1.0f, 0.0f, 0.0f, 0.0f,
									 0.0f, 1.0f, 0.0f, 0.0f,
									 0.0f, 0.0f, 1.0f, 0.0f,
									 0.0f, 0.0f, 0.0f, 1.0f };	
	DirectX::XMFLOAT3 center{ 0.0f, 0.0f, 0.0f };
	DirectX::XMFLOAT3 extents{ 0.0f, 0.0f, 0.0f };
	int colliderType = NONE;
	DirectX::XMFLOAT3 min{ FLT_EPSILON, FLT_EPSILON, FLT_EPSILON };
	DirectX::XMFLOAT3 max{ -FLT_EPSILON, -FLT_EPSILON, -FLT_EPSILON };
	DirectX::XMFLOAT3 boxCorners[8]{};
	float radius = 0.0f;
	float height = 0.0f;
	bool edited = false;

	void CalculateRenderValues();
	bool renderValuesCalculated = false;

	template<class T>
	void serialize(T& archive)
	{
		archive(worldMatrix, center, extents, colliderType, min, max, boxCorners, radius, height);
	}

protected:

	// For boxes
	const int edges[12][2] =
	{
		{0,1}, {0,2}, {1,3}, {2,3},
		{4,5}, {4,6}, {5,7}, {6,7},
		{0,4}, {1,5}, {2,6}, {3,7}
	};
	DirectX::XMFLOAT4 rotationQuat{ 0.0f, 0.0f, 0.0f, 1.0f };

	
};

class ColliderRenderer
{
public :
	
	void Init(GameContext* gameContext);

	ColliderRenderer(GameContext& gameContext);
	~ColliderRenderer() = default;

	void Begin();
	void Draw(const std::vector<std::unique_ptr<ColliderData>>& c, const DirectX::XMFLOAT4& color = { 0, 1, 0, 1 });
	void End();

private :

	GameContext& gameContext;
	
	Microsoft::WRL::ComPtr<ID3D11Buffer> constantBuffer;
	Microsoft::WRL::ComPtr<ID3D11InputLayout> inputLayout;
	Microsoft::WRL::ComPtr<ID3D11Buffer> boxVB, capsuleVB, sphereVB;
	Microsoft::WRL::ComPtr<ID3D11VertexShader> vertexShader;
	Microsoft::WRL::ComPtr<ID3D11PixelShader> pixelShader;

	UINT boxCount = 0, capsuleCount = 0, sphereCount = 0;
};