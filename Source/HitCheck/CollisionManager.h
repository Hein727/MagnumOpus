#pragma once
#include <vector>
#include "../System/GameObject.h"
#include "../System/GameContext.h"

class CollisionManager
{
public:
	CollisionManager(GameContext& gameContext, std::vector<std::unique_ptr<ModelData>>& datas);

	~CollisionManager() = default;

	/*void AddNewCollisionPair(Layer object1, Layer object2)
	{
		collisionMatrix[(int)object1][(int)object2] = true;	
	}*/

	void CheckCursorWithModel();

	void UpdateDatas(std::vector<std::unique_ptr<ModelData>>& datas)
	{
		this->datas = &datas;
	}

private :

	//bool collisionMatrix[(int)Layer::LAYER_COUNT][(int)Layer::LAYER_COUNT];

	GameContext& gameContext;

	std::vector<std::unique_ptr<ModelData>>* datas = nullptr;


};