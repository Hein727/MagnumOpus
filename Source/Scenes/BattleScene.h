#pragma once
 //System includes
#include "../System/Scene.h"
#include "../System/GameObject.h"
#include "../System/GameContext.h"
#include "../System/SubsystemsManager.h"

 //Game component includes
#include "../GameComponents/CombatSystem.h"

// Level editor component includes
#include "../LevelEditor/LevelEditorBridge.h"
#include "../LevelEditor/Grid.h"

// Scene includes
#include "../RenderingComponents/SceneComponents/Environment.h"

// Collision includes
#include "../HitCheck/CollisionManager.h"

#include <memory>

class BattleScene : public Scene
{
public:

	BattleScene(GameContext& gameContext, SceneManager& sceneManager, AssetManager& assetManager);
	~BattleScene() = default;

	void Init() override;
	void Update(float deltaTime) override;
	void ShadowRender(float deltaTime) override;
	void MainRender(float deltaTime) override;
	void Uninit() override;
	void DebugUI() override;
	void HandleInput(std::string input) override;
	std::string GetFileName() { return saveFileName; }
	void SaveScene();
	void LoadScene();

	template<class T>
	void serialize(T& archive)
	{
		archive(*battleObject, lightConstants);
	}

private:

	static constexpr const char* saveFileName = "BattleScene";

	GameContext* gameContext = nullptr;
	SceneManager* sceneManager = nullptr;
	AssetManager* assetManager = nullptr;

	std::unique_ptr<GameObject> battleObject;
	std::unique_ptr<CollisionManager> collisionManager;
	std::unique_ptr<LevelEditorBridge> levelEditorBridge;
	std::unique_ptr<Environment> environment;
};