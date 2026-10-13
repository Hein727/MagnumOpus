#pragma once
#include "../System/GameObject.h"
#include <vector>

class Combatant
{
public:
	virtual ~Combatant() = default;

	virtual std::vector<ModelData*>& GetCombatantDatas() = 0;


	// All for turn system and combat 
	virtual void TakeTurn(int currentTurnIndex) = 0;
	bool GetTurnTaken() { return turnTaken; };
	void SetTurnTaken(bool input) { turnTaken = input; }

private:

	bool turnTaken = false;
};