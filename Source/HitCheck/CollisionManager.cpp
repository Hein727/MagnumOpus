#include "CollisionManager.h"
#include "ColliderData.h"
#include <DirectXCollision.h>

CollisionManager::CollisionManager(GameContext& gameContext, std::vector<std::unique_ptr<ModelData>>& datas) :
	gameContext(gameContext), datas(&datas)
{

}

void CollisionManager::CheckCursorWithModel()
{
	gameContext.input.mouseControl.UpdateMouseRay(gameContext.graphics);

	using namespace DirectX;

	XMFLOAT3 origin = gameContext.input.mouseControl.GetMouseOrigin();
	XMVECTOR Origin = XMLoadFloat3(&origin);	
	XMFLOAT3 dir = gameContext.input.mouseControl.GetMouseDir();
	XMVECTOR Dir = XMLoadFloat3(&dir);	

	float closestDistance = FLT_MAX;	
	ModelData* closestModel = nullptr;

	if (datas == nullptr)
		return;

	for (auto& data : *datas)
	{
		auto& collider = data->GetDefaultColliderData();

		if(collider.colliderType == ColliderType::NONE)
			continue;

		float hitDistance = 0.0f;

		switch (collider.colliderType)
		{
			case ColliderType::BOX:
			{
				DirectX::XMFLOAT3 extents, center, pos = data->GetTranslation();
				extents.x = (collider.max.x - collider.min.x) * 0.5f;	
				extents.y = (collider.max.y - collider.min.y) * 0.5f;
				extents.z = (collider.max.z - collider.min.z) * 0.5f;
				center = { pos.x + extents.x, pos.y + extents.y, pos.z + extents.z };
				BoundingBox box(pos, center);
				if (box.Intersects(Origin, Dir, hitDistance))
				{
					if (hitDistance < closestDistance)
					{
						closestDistance = hitDistance;
						closestModel = data.get();
					}
				}
				break;
			}
			case ColliderType::SPHERE:
			{
				DirectX::XMFLOAT3 center, pos = data->GetTranslation();	
				center.x = pos.x + collider.min.x;
				center.y = pos.y + collider.min.y;
				center.z = pos.z + collider.min.z;
				BoundingSphere sphere(center, collider.radius);
				if (sphere.Intersects(Origin, Dir, hitDistance))
				{
					if (hitDistance < closestDistance)
					{
						closestDistance = hitDistance;
						closestModel = data.get();
					}
				}
				break;
			}
			case ColliderType::ORIENTED_BOX:
			{
				DirectX::XMFLOAT3 extents, center, pos = data->GetTranslation();	
				extents.x = (collider.max.x - collider.min.x) * 0.5f;
				extents.y = (collider.max.y - collider.min.y) * 0.5f;
				extents.z = (collider.max.z - collider.min.z) * 0.5f;
				center = { pos.x + extents.x, pos.y + extents.y, pos.z + extents.z };
				DirectX::XMFLOAT4 rotation = data->GetRotation();
				DirectX::XMVECTOR quat = DirectX::XMQuaternionRotationRollPitchYaw(rotation.x, rotation.y, rotation.z);
				DirectX::XMFLOAT4 orientation;
				DirectX::XMStoreFloat4(&orientation, quat);
				BoundingOrientedBox obb(center, extents, orientation);
				if (obb.Intersects(Origin, Dir, hitDistance))
				{
					if (hitDistance < closestDistance)
					{
						closestDistance = hitDistance;
						closestModel = data.get();
					}
				}
				break;
			}
		}
	}

	if (closestModel)
	{
		closestModel->AABBvsCursor();
	}
}