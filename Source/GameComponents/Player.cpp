#include "Player.h"

Player::Player(GameContext& gameContext, GameObject& gameObject) : gameContext(gameContext)
{
}

void Player::Update(float elapsedTime)
{
	
	
}

void Player::DebugUI()
{

}

void Player::TakeTurn(int currentTurnIndex)
{
	if(gameContext.input.keyboardControl.IsKeyPressed('N'))
	{
		SetTurnTaken(true);
	}
	else
		SetTurnTaken(false);
}