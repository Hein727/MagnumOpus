#include "Oracle.h"	
#include "../System/Randomizer.h"

void Oracle::DecideSpawnEnemy()
{
	int rng = Randomizer(1, 100);

	int amount = 0;

	if (rng >= 1 && rng <= 51)
	{
		amount = 2;
	}
	else if(rng >= 50 && rng <= 70)
	{
		amount = 3;
	}
	else if(rng >= 71 && rng <= 90)
	{
		amount = 4;
	}
	else if(rng >= 85 && rng <= 100)
	{
		amount = 5;
	}
}

int Oracle::DecideEnemyLevel()
{
	int playerLevel = subsystemsManager.GetInstance().subsystems->GetPlayer()->GetPlayerLevelAverage();

	int rng = Randomizer(1, 100);

	int enemyLevel = 0;

	if (rng >= 1 && rng <= 10) { enemyLevel = playerLevel - 2 < 1 ? 1 : playerLevel - 2; }

	if (rng >= 11 && rng <= 30) { enemyLevel = playerLevel - 1 < 1 ? 1 : playerLevel - 1; }

	if (rng >= 31 && rng <= 70) { enemyLevel = playerLevel; }

	if (rng >= 71 && rng <= 90) { enemyLevel = playerLevel + 1 > 99 ? 99 : playerLevel + 1; }

	if (rng >= 91 && rng <= 100) { enemyLevel = playerLevel + 2 > 99 ? 99 : playerLevel + 1; }

	return enemyLevel;
}

