#include "TurnSystem.h"
#include "imgui.h"

TurnSystem::TurnSystem(GameObject& gameObject) : gameObject(gameObject)
{
}

void TurnSystem::Start(Combatant& player, Combatant& enemy)
{
	// Simple one for testing purposes 
	this->player = &player;
	this->enemy = &enemy;

	// Let the player go first for now 
	playerTurn = true;

	currentTurnIndex = 0;
	combatEnded = false;
}

void TurnSystem::Update(float elapsedTime)
{
	if (playerTurn)
	{
		if (player->GetTurnTaken())
		{
			// Increase the index to move to next character
			++currentTurnIndex;

			player->TakeTurn(currentTurnIndex);

			// Normal Actions will reduce a full action point 
			remainingActionCount -= 2;
		}
		else
			player->TakeTurn(currentTurnIndex);

		currentTurnIndex = currentTurnIndex > player->GetCombatantDatas().size() ? 0 : currentTurnIndex;
	}
	else
	{
		if (enemy->GetTurnTaken())
		{
			// Increase the index to move to next character
			++currentTurnIndex;

			enemy->TakeTurn(currentTurnIndex);

			// Normal Actions will reduce a full action point 
			remainingActionCount -= 2;
		}
		else
			enemy->TakeTurn(currentTurnIndex);

		currentTurnIndex = currentTurnIndex > enemy->GetCombatantDatas().size() ? 0 : currentTurnIndex;
	}

	if(::GetAsyncKeyState(VK_TAB) & 0x8000)
	{
		combatEnded = true;
	}

	if (remainingActionCount <= 0)
	{
		playerTurn = !playerTurn;

		remainingActionCount = DEFAULT_ACTION_COUNT;
	}


}

bool TurnSystem::End()
{
	// Another clear for safety and reset the turn index
	if (combatEnded)
	{
		player = nullptr;
		enemy = nullptr;
		currentTurnIndex = 0;
		remainingActionCount = DEFAULT_ACTION_COUNT;	
	}
	
	// return the combat state to tell the game to go back to exploration mode
	return combatEnded;
}

void TurnSystem::DebugUI()
{
	ImGui::Begin("Turn System Debug UI");
	const char* turnText = playerTurn ? "Player" : "Enemy";
	ImGui::Text("Turn: %s", turnText);
	ImGui::Text("Remaining Action Count: %d", remainingActionCount);
	ImGui::Text("Current Turn Index: %d", currentTurnIndex);
	ImGui::End();
}	