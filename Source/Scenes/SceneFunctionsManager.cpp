#include "SceneFunctionsManager.h"
#include <imgui.h>

void Initializer(GameContext& gameContext, SceneManager& sceneManager, AssetManager& assetManager,
	std::unique_ptr<GameObject>& gameObject, std::unique_ptr<CollisionManager>& collisionManager,
	std::unique_ptr<Environment>& environment, std::unique_ptr<LevelEditorBridge>& levelEditorBridge)
{
	gameObject = std::make_unique<GameObject>();

	gameObject->Init(gameContext, assetManager);

	collisionManager = std::make_unique<CollisionManager>(gameContext, gameObject->GetDatas());

	environment = std::make_unique<Environment>();

#ifdef _DEBUG

	levelEditorBridge = std::make_unique<LevelEditorBridge>(gameContext, assetManager, *gameObject, *collisionManager);

#endif
}

void ManagerInit(std::unique_ptr<GameObject>& gameObject, std::unique_ptr<LevelEditorBridge>& levelEditorBridge)
{
#ifdef _DEBUG
	levelEditorBridge->Init();
#endif 
}

void ManagerUpdate(std::unique_ptr<GameObject>& gameObject, std::unique_ptr<LevelEditorBridge>& levelEditorBridge,
	std::unique_ptr<Environment>& environment, float elapsedTime)
{
	gameObject->Update(elapsedTime);

	environment->CaptureEnvironmentProbes(elapsedTime);

	SubsystemsManager::GetInstance().Update(elapsedTime);

#ifdef _DEBUG

	levelEditorBridge->Update(elapsedTime);

#endif
}

void ManagerMainRender(std::unique_ptr<GameObject>& gameObject, std::unique_ptr<Environment>& environment,
	std::unique_ptr<LevelEditorBridge>& levelEditorBridge, float elapsedTime)
{
	environment->Render(elapsedTime);

	gameObject->Render(elapsedTime);

	SubsystemsManager::GetInstance().Render(elapsedTime);

#ifdef _DEBUG

	levelEditorBridge->Render(elapsedTime);

#endif
}