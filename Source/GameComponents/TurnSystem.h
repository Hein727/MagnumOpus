#pragma once
#include "../System/GameObject.h"
#include "Combatant.h"
#include <vector>

#define DEFAULT_ACTION_COUNT 8

class TurnSystem
{
public:
	TurnSystem(GameObject& gameObject);
	~TurnSystem() = default;

	void Start(Combatant& player, Combatant& enemy);
	void Update(float elapsedTime);	
	bool End();
	void DebugUI();	

private:
	GameObject& gameObject;

	// Determine who will go first with speed 
	bool playerTurn = false;

	// This will decide how many turns are left
	// Kinda like SMT / Metaphor
	int remainingActionCount = DEFAULT_ACTION_COUNT;

	Combatant* player = nullptr;
	Combatant* enemy = nullptr;

	int currentTurnIndex = 0;

	bool combatEnded = true;
};