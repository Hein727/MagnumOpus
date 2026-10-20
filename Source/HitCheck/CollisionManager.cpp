#include "CollisionManager.h"
#include <DirectXCollision.h>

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
		auto* box = data->GetAABB();

		if(box == nullptr)
			continue;

		float hitDistance = 0.0f;

		if(box->GetCollider()->Intersects(Origin, Dir, hitDistance))
		{
			if(hitDistance < closestDistance)
			{
				closestDistance = hitDistance;
				closestModel = data.get();
			}
		}
	}

	if (closestModel)
	{
		closestModel->AABBvsCursor();
	}
}