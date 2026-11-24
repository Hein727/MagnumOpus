#include "CapsuleCollision.h"
#include <algorithm>

using namespace DirectX;

struct CapsuleWorld { DirectX::XMVECTOR a, b; float r; };

CapsuleWorld MakeCapsule(const ColliderData& c)
{
	using namespace DirectX;
	XMMATRIX W = XMLoadFloat4x4(&c.worldMatrix);

	XMFLOAT3 center{ (c.min.x + c.max.x) * 0.5f, (c.min.y + c.max.y) * 0.5f, (c.min.z + c.max.z) * 0.5f };
	float half = (std::max)(0.0f, c.height * 0.5f - c.radius);      // half the straight part

	CapsuleWorld cw;
	cw.a = XMVector3Transform(XMVectorSet(center.x, center.y - half, center.z, 1), W);
	cw.b = XMVector3Transform(XMVectorSet(center.x, center.y + half, center.z, 1), W);

	// radius scales with the largest axis scale (keep object scale uniform for exact results)
	float sx = XMVectorGetX(XMVector3Length(W.r[0]));
	float sy = XMVectorGetX(XMVector3Length(W.r[1]));
	float sz = XMVectorGetX(XMVector3Length(W.r[2]));
	cw.r = c.radius * (std::max)({ sx, sy, sz });
	return cw;
}

inline XMVECTOR ClosestPointOnSegment(XMVECTOR a, XMVECTOR b, XMFLOAT3 p)
{
	using namespace DirectX;

	XMVECTOR P = XMLoadFloat3(&p);
	XMVECTOR AB = b - a;
	float len2 = XMVectorGetX(XMVector3Dot(AB, AB));
	if(len2 < FLT_EPSILON)
		return a; // A and B are the same point

	float t = XMVectorGetX(XMVector3Dot(P - a, AB)) / len2;
	t = std::clamp(t, 0.0f, 1.0f);
	return a + AB * t;
}

bool CapsuleVsSphere(const ColliderData& capsule, const BoundingSphere& s)
{
	using namespace DirectX;
	CapsuleWorld cw = MakeCapsule(capsule);	
	XMVECTOR p = XMLoadFloat3(&s.Center);
	XMVECTOR q = ClosestPointOnSegment(cw.a, cw.b, s.Center);
	float r = capsule.radius + s.Radius;
	return XMVectorGetX(XMVector3LengthSq(p - q)) <= r * r;
}

inline float SegSegDistSq(XMVECTOR p1, XMVECTOR q1, XMVECTOR p2, XMVECTOR q2)
{
	XMVECTOR d1 = q1 - p1, d2 = q2 - p2, r = p1 - p2;
	float a = XMVectorGetX(XMVector3Dot(d1, d1));
	float e = XMVectorGetX(XMVector3Dot(d2, d2));
	float f = XMVectorGetX(XMVector3Dot(d2, r));
	float s, t;

	if (a < FLT_EPSILON && e < FLT_EPSILON) { s = t = 0; }
	else if (a < FLT_EPSILON) { s = 0; t = std::clamp(f / e, 0.f, 1.f); }
	else
	{
		float c = XMVectorGetX(XMVector3Dot(d1, r));
		if (e < FLT_EPSILON) { t = 0; s = std::clamp(-c / a, 0.f, 1.f); }
		else
		{
			float b = XMVectorGetX(XMVector3Dot(d1, d2));
			float denom = a * e - b * b;
			s = (denom > 1e-8f) ? std::clamp((b * f - c * e) / denom, 0.f, 1.f) : 0.f;
			t = (b * s + f) / e;
			if (t < 0.f) { t = 0.f; s = std::clamp(-c / a, 0.f, 1.f); }
			else if (t > 1.f) { t = 1.f; s = std::clamp((b - c) / a, 0.f, 1.f); }
		}
	}
	XMVECTOR c1 = p1 + d1 * s, c2 = p2 + d2 * t;
	return XMVectorGetX(XMVector3LengthSq(c1 - c2));
}

bool CapsuleVsCapsule(const ColliderData& c1, const ColliderData& c2)
{
	CapsuleWorld cw1 = MakeCapsule(c1);
	CapsuleWorld cw2 = MakeCapsule(c2);
	float r = c1.radius + c2.radius;
	return SegSegDistSq(cw1.a, cw1.b, cw2.a, cw2.b) <= r * r;
}

bool CapsuleVsOBB(const ColliderData& cap, const BoundingOrientedBox& obb)
{
	CapsuleWorld cw = MakeCapsule(cap);
	XMVECTOR q = XMQuaternionInverse(XMLoadFloat4(&obb.Orientation));
	XMVECTOR cen = XMLoadFloat3(&obb.Center);
	XMVECTOR a = XMVector3Rotate(cw.a - cen, q);
	XMVECTOR b = XMVector3Rotate(cw.b - cen, q);
	XMVECTOR ext = XMLoadFloat3(&obb.Extents);

	auto distSqAt = [&](float t)
		{
			XMVECTOR p = a + (b - a) * t;
			XMVECTOR c = XMVectorClamp(p, -ext, ext);
			return XMVectorGetX(XMVector3LengthSq(p - c));
		};

	float lo = 0.f, hi = 1.f;
	int totalSteps = 30;
	for (int i = 0; i < totalSteps; ++i)
	{
		float m1 = lo + (hi - lo) / 3.f, m2 = hi - (hi - lo) / 3.f;
		if(distSqAt(m1) < distSqAt(m2)) hi = m2;
		else lo = m1;
	}
	return distSqAt((lo + hi) * 0.5f) <= cap.radius * cap.radius;
}

bool CapsuleVsAABB(const ColliderData& cap, const BoundingBox& aabb)
{
	CapsuleWorld cw = MakeCapsule(cap);
	XMVECTOR cen = XMLoadFloat3(&aabb.Center);
	XMVECTOR ext = XMLoadFloat3(&aabb.Extents);
	XMVECTOR a = XMVectorClamp(cw.a - cen, -ext, ext) + cen;
	XMVECTOR b = XMVectorClamp(cw.b - cen, -ext, ext) + cen;
	return SegSegDistSq(cw.a, cw.b, a, b) <= cap.radius * cap.radius;
}