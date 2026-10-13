#pragma once
#include "../System/SubsystemsManager.h"
#include "Oracle.h"
#include "../System/GameObject.h"

class CombatSystem
{
public:
	CombatSystem(GameObject& gameObject);
	~CombatSystem() = default;
	void Update(float elapsedTime);
	void DebugUI();

private:

	GameObject& gameObject;
	SubsystemsManager& subsystemsManager = SubsystemsManager::GetInstance();
};