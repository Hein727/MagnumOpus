#include "SubsystemsManager.h"

void SubsystemsManager::init(GameContext& gameContext, GameObject& gameObject)
{
	this->gameContext = &gameContext;
	this->gameObject = &gameObject;
	subsystems->player = std::make_unique<Player>(gameContext, gameObject);
	subsystems->enemy = std::make_unique<Enemy>(gameContext, gameObject);
	subsystems->turnSystem = std::make_unique<TurnSystem>(gameObject);
}	

void SubsystemsManager::Update(float elapsedTime)
{
	if (subsystems->player)
	{
		subsystems->player->Update(elapsedTime);
	}

	if (subsystems->enemy)
	{
		subsystems->enemy->Update(elapsedTime);
	}

	// Start the battle when the select button is pressed and the player is not in battle	
	if (gameContext->input.keyboardControl.IsKeyPressed(VK_RETURN) && !inBattle)
	{
		inBattle = true;
		subsystems->turnSystem->Start(*subsystems->player, *subsystems->enemy);
	}

	// Check if the battle is over and update
	if(subsystems->turnSystem && inBattle)
	{
		subsystems->turnSystem->Update(elapsedTime);
	}

	if (subsystems->turnSystem->End())
	{
		inBattle = false;
	}
}

void SubsystemsManager::DebugUI()
{
	if (subsystems->player)
	{
		subsystems->player->DebugUI();
	}

	if(subsystems->enemy)
	{
		subsystems->enemy->DebugUI();
	}

	if(subsystems->turnSystem)
	{
		subsystems->turnSystem->DebugUI();
	}
}

void SubsystemsManager::InvokerSystem(ModelData& data)
{
	switch (data.GetTag())
	{
		case Tag::PLAYER:
		{
			if (subsystems->player)
			{
				subsystems->player->SetPlayerModelData(&data);
			}
			break;
		}
		case Tag::ENEMY:
		{
			if (subsystems->enemy)
			{
				subsystems->enemy->SetEnemyModelData(&data);
			}
			break;
		}
	}
}	

void SubsystemsManager::DeletionSystem(ModelData& data)
{
	switch (data.GetTag())
	{
		case Tag::PLAYER:
		{
			if (subsystems->player)
			{
				subsystems->player->DeleteRefPlayerData(&data);
			}
			break;
		}
		case Tag::ENEMY:
		{
			if (subsystems->enemy)
			{
				subsystems->enemy->DeleteRefEnemyData(&data);
			}
			break;
		}
	}
}