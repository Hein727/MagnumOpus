#pragma once
#include "../System/GameContext.h"
#include "../System/GameObject.h"
#include "Combatant.h"
#include <DirectXMath.h>

class Enemy : public Combatant
{
public:

	Enemy(GameContext& gameContext, GameObject& gameObject);
	~Enemy() = default;

	void Update(float elapsedTime);
	void Render(float elapsedTime);
	void DebugUI();
	void TakeTurn(int currentTurnIndex);

private:

	std::vector<ModelData*> enemyDatas;
	GameContext& gameContext;

public:

	void SetEnemyModelData(ModelData* modelData)
	{
		enemyDatas.emplace_back(modelData);
	}

	void DeleteRefEnemyData(ModelData* modelData)
	{
		auto newEnd = std::remove(enemyDatas.begin(), enemyDatas.end(), modelData);

		enemyDatas.erase(newEnd, enemyDatas.end());
	}

	std::vector<ModelData*>& GetCombatantDatas()
	{
		return enemyDatas;
	}

	void SetStats(int level)
	{
		int adjustedHP = DEFAULT_HP;
		int adjustedAttack = DEFAULT_ATTACK;
		float multiplier = 0.5f;

		for (int i = 1; i < level; ++i)
		{
			adjustedHP += static_cast<int>(adjustedHP * multiplier);
			adjustedAttack += static_cast<int>(adjustedAttack * multiplier);
		}

		for (auto& enemy : enemyDatas)
		{
			auto stats = enemy->GetStats();

			if (stats.isAlive) continue;

			stats.hp = adjustedHP;
			stats.attack = adjustedAttack;
			stats.level = level;
			stats.isAlive = true;
		}
	}

};