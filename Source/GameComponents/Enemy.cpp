#include "Enemy.h"

Enemy::Enemy(GameContext& gameContext, GameObject& gameObject) : gameContext(gameContext)
{
}

void Enemy::Update(float elapsedTime)
{

}

void Enemy::Render(float elapsedTime)
{
	for (auto& enemyData : enemyDatas)
	{
		auto modelData = enemyData->GetModel();
		if (modelData)
		{
			modelData->Render(enemyData->GetWorld());
		}
	}
}

void Enemy::DebugUI()
{
	
}

void Enemy::TakeTurn(int currentTurnIndex)
{
	int buffer = 144;

	if (buffer <= 0)
	{
		SetTurnTaken(true);
	}

	--buffer;
}