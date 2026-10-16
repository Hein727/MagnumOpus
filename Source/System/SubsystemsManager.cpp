#include "SubsystemsManager.h"

void SubsystemsManager::init(GameContext& gameContext, GameObject& gameObject)
{
	this->gameContext = &gameContext;
	this->gameObject = &gameObject;
	subsystems->player = std::make_unique<Player>(gameContext, gameObject);
}	

void SubsystemsManager::Update(float elapsedTime)
{
	if (subsystems->player)
	{
		subsystems->player->Update(elapsedTime);
	}
}

void SubsystemsManager::Render(float elapsedTime)
{
	if (subsystems->player)
	{
		subsystems->player->Render(elapsedTime);
	}
}

void SubsystemsManager::DebugUI()
{
	if (subsystems->player)
	{
		subsystems->player->DebugUI();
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