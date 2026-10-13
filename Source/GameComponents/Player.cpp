#include "Player.h"

Player::Player(GameContext& gameContext, GameObject& gameObject) : gameContext(gameContext)
{
}

void Player::Update(float elapsedTime)
{
	
}

void Player::Render(float elapsedTime)
{
	for (auto& playerData : playerDatas)
	{
		auto modelData = playerData->GetModel();
		if (modelData)
		{
			modelData->Render(playerData->GetWorld());
		}
	}	
}

void Player::DebugUI()
{

}

void Player::TakeTurn(int currentTurnIndex)
{
	if (::GetAsyncKeyState('N') & 0x000008)
	{
		SetTurnTaken(true);
	}
}