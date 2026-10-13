#pragma once
#include "../System/GameContext.h"
#include <DirectXMath.h>
#include <vector>

struct Particle
{
	DirectX::XMFLOAT3 position;
	DirectX::XMFLOAT3 velocity;

	float lifetime = 0.0f;
	float maxLifetime = 0.0f;

	float size = 0.2f;

	DirectX::XMFLOAT4 color = { 0.0f, 0.0f, 0.0f, 0.0f };

	bool isAlive = false;
};

class RainSystem
{
public:
	RainSystem(GameContext& gameContext);
	~RainSystem() = default;
	
	void Update(float elapsedTime);
	void Render(float elapsedTime);

private:

	void RespawnParticle(Particle& particle);

	GameContext& gameContext;

	std::vector<Particle> particles;

	DirectX::XMFLOAT3 emitterPosition = { 0, 0, 0 };
	float spawnHeight = 15.0f;
};