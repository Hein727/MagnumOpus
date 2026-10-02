#include "Player.h"

Player::Player(GameContext& gameContext, GameObject& gameObject) : gameContext(gameContext)
{
	playerData.modelData = gameObject.GetModelData("Player");
}

void Player::Update(float elapsedTime)
{
	// Update player logic here
}

void Player::Render(float elapsedTime)
{
	if(playerData.modelData && playerData.modelData->GetModel())
	{
		gameContext.graphics.coordinate_system_transform(graphics::RHS_Y_UP, 0.01f);
		playerData.modelData->GetModel()->Render(playerData.modelData->GetWorld());
		gameContext.graphics.coordinate_system_transform(graphics::RHS_Y_UP);
	}
}

void Player::DebugUI()
{

}