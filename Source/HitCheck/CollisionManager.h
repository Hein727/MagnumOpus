#pragma once
#include <vector>
#include "../System/GameObject.h"
#include "../System/GameContext.h"

class CollisionManager
{
public:
	CollisionManager(GameContext& gameContext, std::vector<std::unique_ptr<ModelData>>& datas);

	~CollisionManager() = default;

	void CheckCursorWithModel();

	void UpdateDatas(std::vector<std::unique_ptr<ModelData>>& datas)
	{
		this->datas = &datas;
	}

	void ExplorationCollisionCheck();	

private :

	GameContext& gameContext;

	std::vector<std::unique_ptr<ModelData>>* datas = nullptr;

	ModelData* playerData = nullptr;

	std::vector<ModelData*> inRangeDatas;

	float explorationCheckRange = 50.0f;
};