#include "ColliderData.h"
#include "imgui.h"
#include "../System/Misc.h"
#include "../RenderingComponents/Shader.h"
#include <algorithm>

struct LineVertex
{
	DirectX::XMFLOAT3 pos;
	float side;
};

static void BuildBoxLines(std::vector<LineVertex>& v)
{
	auto corner = [](int k)
		{
			return DirectX::XMFLOAT3{ (k & 1) ? 1.0f : -1.0f,
										(k & 2) ? 1.0f : -1.0f,
										(k & 4) ? 1.0f : -1.0f };
		};

	// corners that differ by one bit are joined by an edge, which gives 12 edges
	for (int i = 0; i < 8; ++i)
		for (int bit = 1; bit <= 4; bit <<= 1)
			if (!(i & bit))
			{
				v.push_back({ corner(i), 0.f });
				v.push_back({ corner(i | bit), 0.f });
			}
}

static void BuildCapsuleLines(std::vector<LineVertex>& v, int seg = 24)
{
	auto line = [&](DirectX::XMFLOAT3 a, float sa, DirectX::XMFLOAT3 b, float sb)
		{
			v.push_back({ a, sa });
			v.push_back({ b, sb });
		};

	// Two end circles
	for(int s = -1; s <= 1; s += 2)
		for (int i = 0; i < seg; ++i)
		{
			float a0 = DirectX::XM_2PI * i / seg;
			float a1 = DirectX::XM_2PI * (i + 1) / seg;
			line({ cosf(a0), 0, sinf(a0) }, (float)s, { cosf(a1), 0, sinf(a1) }, (float)s);
		}

	// Four vertical side lines
	for (int k = 0; k < 4; ++k)
	{
		float a = DirectX::XM_PIDIV2 * k;
		line({ cosf(a), 0, sinf(a) }, -1.f, { cosf(a), 0, sinf(a) }, +1.f);
	}

	// Hemisphere arcs in the XY and ZY planes
	for(int  s = -1; s <= 1; s += 2)
		for (int plane = 0; plane < 2; ++plane)
			for (int i = 0; i < seg / 2; ++i)
			{
				float a0 = DirectX::XM_PI * i / (seg / 2);
				float a1 = DirectX::XM_PI * (i + 1) / (seg / 2);
				auto p = [&](float a)
					{
						float h = cosf(a), y = s * sinf(a);
						return plane == 0 ? DirectX::XMFLOAT3{ h, y, 0 }
						: DirectX::XMFLOAT3{ 0, y, h };
					};
				line(p(a0), (float)s, p(a1), (float)s);
			}
}

inline void GetCenterExtents(const DirectX::XMFLOAT3& min, const DirectX::XMFLOAT3& max, DirectX::XMFLOAT3& center, DirectX::XMFLOAT3& extents)
{
	center.x = (min.x + max.x) * 0.5f;
	center.y = (min.y + max.y) * 0.5f;
	center.z = (min.z + max.z) * 0.5f;
	extents.x = (max.x - min.x) * 0.5f;
	extents.y = (max.y - min.y) * 0.5f;
	extents.z = (max.z - min.z) * 0.5f;
}

inline void GetCorners(const DirectX::XMFLOAT3& center, const DirectX::XMFLOAT3& extents,DirectX::XMFLOAT3 boxCorners[8])
{
	boxCorners[0] = { center.x - extents.x, center.y - extents.y, center.z - extents.z };
	boxCorners[1] = { center.x + extents.x, center.y - extents.y, center.z - extents.z };
	boxCorners[2] = { center.x - extents.x, center.y + extents.y, center.z - extents.z };
	boxCorners[3] = { center.x + extents.x, center.y + extents.y, center.z - extents.z };
	boxCorners[4] = { center.x - extents.x, center.y - extents.y, center.z + extents.z };
	boxCorners[5] = { center.x + extents.x, center.y - extents.y, center.z + extents.z };
	boxCorners[6] = { center.x - extents.x, center.y + extents.y, center.z + extents.z };
	boxCorners[7] = { center.x + extents.x, center.y + extents.y, center.z + extents.z };
}

inline void GetRadius(const DirectX::XMFLOAT3& extents, float& radius)
{
	radius = (extents.x + extents.z) * 0.5f;
}

inline void GetHeight(const DirectX::XMFLOAT3& extents, float& height)
{
	height = extents.y * 2.0f;
}

/////////////////////////////////////////////////////////////////////////////////////////

ColliderRenderer::ColliderRenderer(GameContext& gameContext) : gameContext(gameContext)
{
	auto device = gameContext.graphics.GetDevice();

	HRESULT hr = S_OK;

	D3D11_BUFFER_DESC bufferDesc{};
	bufferDesc.ByteWidth = sizeof(ColliderData::ConstantBufferData);
	bufferDesc.Usage = D3D11_USAGE_DEFAULT;
	bufferDesc.BindFlags = D3D11_BIND_CONSTANT_BUFFER;
	bufferDesc.CPUAccessFlags = 0;
	bufferDesc.MiscFlags = 0;
	bufferDesc.StructureByteStride = 0;
	hr = device->CreateBuffer(&bufferDesc, nullptr, constantBuffer.GetAddressOf());
	_ASSERT_EXPR(SUCCEEDED(hr), trace_back(hr));

	D3D11_INPUT_ELEMENT_DESC inputElementDesc[] =
	{
		 { "POSITION", 0, DXGI_FORMAT_R32G32B32_FLOAT, 0, 0,  D3D11_INPUT_PER_VERTEX_DATA, 0 },
		 { "TEXCOORD", 0, DXGI_FORMAT_R32_FLOAT,       0, 12, D3D11_INPUT_PER_VERTEX_DATA, 0 },
	};

	hr = createVsFromCso(device, "Shader\\ColliderShaderVS.cso", vertexShader.ReleaseAndGetAddressOf(),
		inputLayout.ReleaseAndGetAddressOf(), inputElementDesc, _countof(inputElementDesc));
	_ASSERT_EXPR(SUCCEEDED(hr), trace_back(hr));
	hr = createPsFromCso(device, "Shader\\ColliderShaderPS.cso", pixelShader.ReleaseAndGetAddressOf());
	_ASSERT_EXPR(SUCCEEDED(hr), trace_back(hr));

	auto makeVB = [&](const std::vector<LineVertex>& v, Microsoft::WRL::ComPtr<ID3D11Buffer>& out, UINT& count)
		{
			count = static_cast<UINT>(v.size());
			D3D11_BUFFER_DESC d{};
			d.ByteWidth = static_cast<UINT>(sizeof(LineVertex) * count);
			d.Usage = D3D11_USAGE_IMMUTABLE;
			d.BindFlags = D3D11_BIND_VERTEX_BUFFER;
			D3D11_SUBRESOURCE_DATA s{};
			s.pSysMem = v.data();
			hr = device->CreateBuffer(&d, &s, out.GetAddressOf());
			_ASSERT_EXPR(SUCCEEDED(hr), trace_back(hr));
		};
	std::vector<LineVertex> v;
	BuildBoxLines(v);
	makeVB(v, boxVB, boxCount);
	v.clear();
	BuildCapsuleLines(v);
	makeVB(v, capsuleVB, capsuleCount);
}

void ColliderRenderer::Begin()
{
	auto context = gameContext.graphics.GetDeviceContext();

	context->IASetInputLayout(inputLayout.Get());
	context->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_LINESTRIP);
	context->VSSetShader(vertexShader.Get(), nullptr, 0);
	context->PSSetShader(pixelShader.Get(), nullptr, 0);
	context->VSSetConstantBuffers(1, 1, constantBuffer.GetAddressOf());
	context->PSSetConstantBuffers(1, 1, constantBuffer.GetAddressOf());

	gameContext.graphics.SetRasterizerState(graphics::FS_OFF_CB_OFF_CW_OFF);
	gameContext.graphics.SetDepthStencilState(graphics::DEPTH_READONLY);
}

void ColliderRenderer::Draw(const std::vector<std::unique_ptr<ColliderData>>& c, const DirectX::XMFLOAT4& color)
{
	auto context = gameContext.graphics.GetDeviceContext();

	for (auto& c : c)
	{
		if (c->colliderType == NONE) continue;

		using namespace DirectX;
		ColliderData::ConstantBufferData cb{};
		if (c->colliderType == BOX)
		{
			GetCenterExtents(c->min, c->max, c->center, c->extents);

			XMFLOAT4X4 m;
			XMStoreFloat4x4(&m, XMLoadFloat4x4(&c->worldMatrix));

			XMFLOAT3 wc;
			XMStoreFloat3(&wc, XMVector3Transform(XMLoadFloat3(&c->center), XMLoadFloat4x4(&c->worldMatrix)));

			XMFLOAT3 we;
			we.x = fabsf(m._11) * c->extents.x + fabsf(m._21) * c->extents.y + fabsf(m._31) * c->extents.z;
			we.y = fabsf(m._12) * c->extents.x + fabsf(m._22) * c->extents.y + fabsf(m._32) * c->extents.z;
			we.z = fabsf(m._13) * c->extents.x + fabsf(m._23) * c->extents.y + fabsf(m._33) * c->extents.z;

			XMStoreFloat4x4(&cb.worldMatrix, XMMatrixTranslation(wc.x, wc.y, wc.z));
			cb.extents = we;
		}
		else
		{
			cb.worldMatrix = c->worldMatrix;
			cb.extents = c->extents;
		}
		cb.color = color;
		cb.type = (c->colliderType == BOX || c->colliderType == ORIENTED_BOX) ? 1 : (c->colliderType == SPHERE) ? 2 : 3;
		cb.radius = c->radius;
		cb.halfCyl = (cb.type == 3) ? (std::max)(0.0f, c->height * 0.5f - c->radius) : 0.0f;
		context->UpdateSubresource(constantBuffer.Get(), 0, nullptr, &cb, 0, 0);

		const bool isBox = (cb.type == 1);
		ID3D11Buffer* vb = isBox ? boxVB.Get() : capsuleVB.Get();
		UINT stride = sizeof(LineVertex), offset = 0;
		context->IASetVertexBuffers(0, 1, &vb, &stride, &offset);
		context->Draw(isBox ? boxCount : capsuleCount, 0);
	}
}

void ColliderRenderer::End()
{
	auto context = gameContext.graphics.GetDeviceContext();
	context->IASetInputLayout(nullptr);
	context->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST);
	context->VSSetShader(nullptr, nullptr, 0);
	context->PSSetShader(nullptr, nullptr, 0);
	gameContext.graphics.SetRasterizerState(graphics::FS_ON_CB_OFF_CW_OFF);
	gameContext.graphics.SetDepthStencilState(graphics::DEPTH_MASK_ALL);
}

///////////////////////////////////////////////////////////////////////////

void ColliderData::CalculateRenderValues()
{
	GetCenterExtents(min, max, center, extents);
	GetCorners(center, extents, boxCorners);
	GetRadius(extents, radius);
	GetHeight(extents, height);
}