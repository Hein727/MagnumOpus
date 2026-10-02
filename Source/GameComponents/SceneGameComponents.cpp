#include "SceneGameComponents.h"

SceneGameComponents::SceneGameComponents(GameContext& gameContext, GameObject& gameObject)
{
	//player = std::make_unique<Player>(gameContext, gameObject);
}

void SceneGameComponents::Update(float elapsedTime)
{
	if (player)
	{
		player->Update(elapsedTime);
	}

}

void SceneGameComponents::Render(float elapsedTime)
{
	if (player)
	{
		player->Render(elapsedTime);
	}

}

void SceneGameComponents::DebugUI()
{
	if (player)
	{
		player->DebugUI();
	}

}	