#pragma once
#include "../System/GameContext.h"
#include "../System/GameObject.h"
#include "Combatant.h"	
#include <DirectXMath.h>

class Player : public Combatant
{
public:

	Player(GameContext& gameContext, GameObject& gameObject);
	~Player() = default;

	void Update(float elapsedTime);
	void Render(float elapsedTime);
	void DebugUI();
	void TakeTurn(int currentTurnIndex);

private:

	std::vector<ModelData*> playerDatas;
	GameContext& gameContext;

public:

	void SetPlayerModelData(ModelData* modelData)
	{
		playerDatas.emplace_back(modelData);
	}

	void DeleteRefPlayerData(ModelData* modelData)
	{
		auto newEnd = std::remove(playerDatas.begin(), playerDatas.end(),modelData);

		playerDatas.erase(newEnd, playerDatas.end());
	}

	std::vector<ModelData*>& GetCombatantDatas()
	{
		return playerDatas;
	}

	int GetPlayerLevelAverage()
	{
		int result = 0;

		for (auto& players : playerDatas)
		{
			result += players->GetStats().level;
		}

		return result / playerDatas.size();	
	}

	void CalPlayerStatIncrease()
	{
		float multiplier = 0.75f;

		// Increase the stats of alive party members after battle
		for (auto& player : playerDatas)
		{
			auto stats = player->GetStats();

			if (!stats.isAlive) continue;
			
			stats.hp += static_cast<int>(stats.hp * multiplier);
			stats.attack += static_cast<int>(stats.attack * multiplier);
			stats.level += 1;
		}
	}
};