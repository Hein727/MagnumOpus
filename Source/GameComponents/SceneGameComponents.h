#pragma once
#include "Player.h"
#include <memory>

// Write all the scene game components here 

class SceneGameComponents
{
public:
	SceneGameComponents(GameContext& gameContext, GameObject& gameObject);
	~SceneGameComponents() = default;	

	void Update(float elapsedTime);
	void Render(float elapsedTime);	
	void DebugUI();

private:

	std::unique_ptr<Player> player;
};