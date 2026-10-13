#pragma once
// System includes
#include "../System/Scene.h"
#include "../System/GameObject.h"
#include "../System/GameContext.h"
#include "../System/SubsystemsManager.h"

// Game component includes
#include "../GameComponents/CombatSystem.h"

// Level editor component includes
#include "../LevelEditor/LevelEditorBridge.h"
#include "../LevelEditor/Grid.h"

// Scene includes
#include "../RenderingComponents/SceneComponents/Environment.h"

// Collision includes
#include "../HitCheck/CollisionManager.h"

#include <memory>

void Initializer(GameContext& gameContext, SceneManager& sceneManager, AssetManager& assetManager,
	std::unique_ptr<GameObject>& gameObject, std::unique_ptr<CollisionManager>& collisionManager,
	std::unique_ptr<Environment>& environment, std::unique_ptr<LevelEditorBridge>& levelEditorBridge);

void ManagerInit(std::unique_ptr<GameObject>& gameObject, std::unique_ptr<LevelEditorBridge>& levelEditorBridge);

void ManagerUpdate(std::unique_ptr<GameObject>& gameObject, std::unique_ptr<LevelEditorBridge>& levelEditorBridge,
	std::unique_ptr<Environment>& environment, float elapsedTime);

void ManagerMainRender(std::unique_ptr<GameObject>& gameObject, std::unique_ptr<Environment>& environment,
	std::unique_ptr<LevelEditorBridge>& levelEditorBridge, float elapsedTime);