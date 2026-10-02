#include "RainSystem.h"
#include "../System/Randomizer.h"

RainSystem::RainSystem(GameContext& gameContext)
	: gameContext(gameContext)
{
	particles.resize(1000);

	for(auto& particle : particles)
	{
		RespawnParticle(particle);
	}
}

void RainSystem::RespawnParticle(Particle& particle)
{
	particle.isAlive = true;

	particle.position = {
		emitterPosition.x + Randomizer(-5.0f, 5.0f),
		emitterPosition.y + spawnHeight,
		emitterPosition.z + Randomizer(-5.0f, 5.0f)
	};

	particle.velocity =
	{
		0.0f,
		-10.0f,
		0.0f
	};

	particle.lifetime = 2.0f;
	particle.maxLifetime = 2.0f;

	particle.size = 0.2f;

	particle.color = { 1,1,1,0.5f };
}

void RainSystem::Update(float elapsedTime)
{
	emitterPosition = gameContext.input.cameraControls.get_position();

	for (auto& particle : particles)
	{
		if (!particle.isAlive)
			continue;

		particle.position.x += particle.velocity.x * elapsedTime;
		particle.position.y += particle.velocity.y * elapsedTime;
		particle.position.z += particle.velocity.z * elapsedTime;

		particle.lifetime -= elapsedTime;

		if (particle.lifetime <= 0.0f)
		{
			RespawnParticle(particle);
		}
	}
}

