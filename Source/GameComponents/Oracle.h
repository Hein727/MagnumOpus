#pragma once
#include "Enemy.h"
#include "../System/GameObject.h"
#include "../System/SubsystemsManager.h"

class Oracle
{
public:

	Oracle(GameObject& gameObject) : gameObject(gameObject) {}
	~Oracle() = default;

	void DecideSpawnEnemy();

	int DecideEnemyLevel();

private:
	GameObject& gameObject;

	SubsystemsManager& subsystemsManager = SubsystemsManager::GetInstance();
};
