#pragma once
#include "../System/GameContext.h"
#include "GameObject.h"
#include "../GameComponents/Player.h"
#include "../GameComponents/Enemy.h"
#include "../GameComponents/TurnSystem.h"	
#include <memory>

class SubsystemsManager
{
private:
	SubsystemsManager() {};

public:
	static SubsystemsManager& GetInstance()
	{
		static SubsystemsManager instance;
		return instance;
	}

	struct Subsystems
	{
		std::unique_ptr<Player> player;
		std::unique_ptr<Enemy> enemy;
		std::unique_ptr<TurnSystem> turnSystem;	

		Player* GetPlayer() const { return player.get(); }
		Enemy* GetEnemy() const { return enemy.get(); }
		TurnSystem* GetTurnSystem() const { return turnSystem.get(); }
	};
	std::unique_ptr<Subsystems> subsystems = std::make_unique<Subsystems>();

	// For distributing game objects to subsystems
	void InvokerSystem(ModelData& data);

	// For detecting game objects that are deleted in the level editor and removing them from the subsystems	
	void DeletionSystem(ModelData& data);

	~SubsystemsManager() = default;

	void init(GameContext& gameContext, GameObject& gameObject);	

	void Update(float elapsedTime);

	void DebugUI();

private :
	GameContext* gameContext = nullptr;
	GameObject* gameObject = nullptr;

	bool inBattle = false;	
};
