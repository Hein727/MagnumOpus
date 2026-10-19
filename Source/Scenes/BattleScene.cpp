#include "BattleScene.h"
#include "../System/SceneIO.h"
#include "SceneFunctionsManager.h"
#include "../RenderingComponents/ShadingSetup.h"

#include <DirectXMath.h>
#include <imgui.h>

BattleScene::BattleScene(GameContext& gameContext, SceneManager& sceneManager, AssetManager& assetManager)
	: gameContext(&gameContext), sceneManager(&sceneManager), assetManager(&assetManager)
{
	Initializer(gameContext, sceneManager, assetManager, battleObject, collisionManager, environment, levelEditorBridge);	
}

void BattleScene::Init()
{
	lightConstants.directionalLights.direction = SUN_LIGHTING_DIRECTION;
	lightConstants.directionalLights.color = SUN_LIGHTING_COLOR;

	environment->Init(*gameContext, *battleObject, lightConstants, lightConstantBuffer);

	SubsystemsManager::GetInstance().init(*gameContext, *battleObject);

	ManagerInit(battleObject, levelEditorBridge);
}

void BattleScene::Update(float elapsedTime)
{
	ManagerUpdate(battleObject, levelEditorBridge, environment, elapsedTime);
}

void BattleScene::ShadowRender(float elapsedTime)
{
	UpdateConstantBuffer(*gameContext, lightConstantBuffer, lightConstants, LIGHT_SHADER_SLOT);
	environment->ShadowRender(elapsedTime);
}

void BattleScene::MainRender(float elapsedTime)
{
	ManagerMainRender(battleObject, environment, levelEditorBridge, elapsedTime);
}

void BattleScene::Uninit()
{
	// Uninitialization logic if needed
}

void BattleScene::DebugUI()
{
	battleObject->DebugUI();

	SubsystemsManager::GetInstance().DebugUI();

#ifdef _DEBUG
	levelEditorBridge->DebugUI();

	ImGui::Begin(saveFileName);
	if (ImGui::CollapsingHeader("lights"))
	{
		ImGui::ColorEdit3("ambientColor", &lightConstants.ambientColor.x);
		ImGui::DragFloat4("directionalLights.direction", &lightConstants.directionalLights.direction.x, 0.01f, -1.0f, 1.0f);
		ImGui::ColorEdit3("directionalLights.color", &lightConstants.directionalLights.color.x);
	}
	if (ImGui::CollapsingHeader("Scene Save/Load"))
	{
		if (ImGui::Button("Save Scene"))
		{
			SaveScene();
		}
		if (ImGui::Button("Load Scene"))
		{
			LoadScene();
		}
	}
	ImGui::End();

#endif

	environment->DebugUI();
}

void BattleScene::HandleInput(std::string input)
{
	if (input.empty()) return;

	battleObject->HandleInput(input);
}

void BattleScene::SaveScene()
{
#if _DEBUG
	SaveSceneData(saveFileName, *this, false);
#else
	SaveSceneData(saveFileName, *this, true);
#endif
}

void BattleScene::LoadScene()
{
#if _DEBUG
	LoadSceneData(saveFileName, *this, false);
#else
	LoadSceneData(saveFileName, *this, true);
#endif

	battleObject->RestoreRuntimeData(*gameContext, *assetManager);
	battleObject->ReorganizeDataByTags();

	collisionManager->UpdateDatas(battleObject->GetDatas());
}