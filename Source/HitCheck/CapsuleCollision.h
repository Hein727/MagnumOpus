#pragma once
#include <DirectXMath.h>
#include <DirectXCollision.h>
#include "ColliderData.h"

bool CapsuleVsSphere(const ColliderData& capsule, const DirectX::BoundingSphere& s);
bool CapsuleVsCapsule(const ColliderData& capsuleA, const ColliderData& capsuleB);
bool CapsuleVsOBB(const ColliderData& capsule, const DirectX::BoundingOrientedBox& obb);
bool CapsuleVsAABB(const ColliderData& capsule, const DirectX::BoundingBox& aabb);