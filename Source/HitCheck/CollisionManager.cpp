#include "CollisionManager.h"
#include "ColliderData.h"
#include <DirectXCollision.h>
#include <functional>
#include "CapsuleCollision.h"

struct Colliders
{
	DirectX::BoundingBox aabb;
	DirectX::BoundingOrientedBox obb;
	DirectX::BoundingSphere sphere;
	// no need to declare anything for capsule, as it is handled separately
};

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

inline bool AND(ModelData& a, ModelData& b)
{
	return (a.GetLayer() & b.GetMask()) != 0 && (b.GetLayer() & a.GetMask()) != 0;
}

inline bool OR(ModelData& a, ModelData& b)
{
	return (a.GetLayer() & b.GetMask()) != 0 || (b.GetLayer() & a.GetMask()) != 0;
}

inline bool CheckCollisionBetweenModels(ModelData* dataA, ModelData* dataB, std::function<bool(ModelData& a, ModelData& b)> f)
{
	if (!dataA || !dataB) return false;
	if (!f(*dataA, *dataB)) return false;
	auto& colliderA = dataA->GetDefaultColliderData(), colliderB = dataB->GetDefaultColliderData();
	
	switch (colliderA.colliderType)
	{
		case ColliderType::BOX:
		{

		}
	}

}

void CollisionManager::ExplorationCollisionCheck()
{
	if (!datas) return;

	if (!playerData)
	{
		for (auto& data : *datas)
		{
			if (data->GetTag() == Tag::PLAYER)
			{
				playerData = data.get();
				break;
			}
		}
	}

	if (!playerData) return;

	inRangeDatas.clear();

	const DirectX::XMVECTOR playerPos = DirectX::XMLoadFloat3(&playerData->GetTranslation());
	const float rangeSquared = explorationCheckRange * explorationCheckRange;

	for (auto& data : *datas)
	{
		if(data.get() == playerData) continue;
		const DirectX::XMVECTOR dataPos = DirectX::XMLoadFloat3(&data->GetTranslation());
		const DirectX::XMVECTOR diff = DirectX::XMVectorSubtract(dataPos, playerPos);
		const float distanceSquared = DirectX::XMVectorGetX(DirectX::XMVector3LengthSq(diff));
		if (distanceSquared <= rangeSquared)
		{
			inRangeDatas.push_back(data.get());
		}
	}

	for(size_t i = 0; i < inRangeDatas.size(); ++i)
	{
		ModelData* dataA = inRangeDatas[i];
		for(size_t j = 0; j < inRangeDatas.size(); ++j)
		{
			if (i == j) continue;
			ModelData* dataB = inRangeDatas[j];	
			
			switch (dataA->GetLayer())
			{
				case LAYER_DEFAULT:
				{
					
				}
			}
		}
	}
	
}

