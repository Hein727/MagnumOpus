#include "Enemy.h"
#include "imgui.h"

Enemy::Enemy(GameContext& gameContext, GameObject& gameObject) : gameContext(gameContext)
{
}

void Enemy::Update(float elapsedTime)
{

}

void Enemy::DebugUI()
{
	ImGui::Begin("Enemy Debug UI");
	ImGui::Text("Buffer:%d", buffer);
	ImGui::End();
}

void Enemy::TakeTurn(int currentTurnIndex)
{
	if (buffer <= 0)
	{
		SetTurnTaken(true);

		buffer = 144; // Reset the buffer for the next turn
	}
	else
		SetTurnTaken(false);

	--buffer;
}