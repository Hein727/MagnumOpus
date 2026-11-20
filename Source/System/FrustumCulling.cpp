#include "FrustumCulling.h"

void FrustumCulling::Update(float elapsedTime)
{
	DirectX::XMFLOAT4X4 projectionMatrix = cam->get_projection();

	DirectX::BoundingFrustum::CreateFromMatrix(frustum, DirectX::XMLoadFloat4x4(&projectionMatrix));

	DirectX::XMFLOAT4X4 viewMatrix = cam->get_view();

	frustum.Transform(frustum, DirectX::XMMatrixInverse(nullptr, DirectX::XMLoadFloat4x4(&viewMatrix)));
}

bool FrustumCulling::IsInsideFrustum(const ColliderData* data) const
{
	switch (data->colliderType)
	{
		case ColliderType::BOX:
		{
			DirectX::XMFLOAT3 center, extents;
			center.x = (data->min.x + data->max.x) * 0.5f;
			center.y = (data->min.y + data->max.y) * 0.5f;
			center.z = (data->min.z + data->max.z) * 0.5f;
			extents.x = (data->max.x - data->min.x) * 0.5f;
			extents.y = (data->max.y - data->min.y) * 0.5f;
			extents.z = (data->max.z - data->min.z) * 0.5f;
			DirectX::BoundingBox box(center, extents);
			return frustum.Intersects(box);
		}
		case ColliderType::SPHERE:
		{
			DirectX::XMFLOAT3 center;
			center.x = (data->min.x + data->max.x) * 0.5f;
			center.y = (data->min.y + data->max.y) * 0.5f;
			center.z = (data->min.z + data->max.z) * 0.5f;
			DirectX::BoundingSphere sphere(center, data->radius);
			return frustum.Intersects(sphere);
		}
		case ColliderType::CAPSULE:
		{
			DirectX::XMFLOAT3 center{ (data->min.x + data->max.x) * 0.5f,
								(data->min.y + data->max.y) * 0.5f,
								(data->min.z + data->max.z) * 0.5f };
			float r = data->height * 0.5f;     // half the total height covers both caps
			DirectX::BoundingSphere sphere(center, (std::max)(r, data->radius));
			return frustum.Intersects(sphere);
		}
		case ColliderType::ORIENTED_BOX:
		{
			// For oriented box, we can approximate it with a bounding box for frustum culling
			DirectX::XMFLOAT3 center, extents;
			center.x = (data->min.x + data->max.x) * 0.5f;
			center.y = (data->min.y + data->max.y) * 0.5f;
			center.z = (data->min.z + data->max.z) * 0.5f;
			extents.x = (data->max.x - data->min.x) * 0.5f;
			extents.y = (data->max.y - data->min.y) * 0.5f;
			extents.z = (data->max.z - data->min.z) * 0.5f;
			DirectX::BoundingBox box(center, extents);
			return frustum.Intersects(box);
		}
		case ColliderType::NONE:
			default:
				return true; // If no collider, consider it inside the frustum
	}
}