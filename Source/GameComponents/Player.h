#pragma once
#include "../System/GameContext.h"
#include "../System/GameObject.h"
#include <DirectXMath.h>

class Player
{
public:

	Player(GameContext& gameContext, GameObject& gameObject);
	~Player() = default;

	void Update(float elapsedTime);
	void Render(float elapsedTime);
	void DebugUI();

private:

	struct PlayerData
	{
		// Position and orientation datas are in GameObject
		ModelData* modelData = nullptr;
		int hp = 100;
	};
	PlayerData playerData;
	GameContext& gameContext;

public:

	PlayerData& GetPlayerDataRef() { return playerData; }
};