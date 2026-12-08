#pragma once
#include <DirectXMath.h>
#include <vector>
#include <memory>
#include <unordered_map>

#include "Serializer.h"
#include "SceneManager.h"
#include "AssetManager.h"
#include "../LevelEditor/Grid.h"
#include "../HitCheck/ColliderData.h"
#include "../RenderingComponents/GltfModel.h"

#define IMMORTAL -1
#define NO_ATTACK -1
#define NO_LEVEL -1
#define DEFAULT_HP 100
#define DEFAULT_ATTACK 10
#define DEFAULT_LEVEL 1	

enum Tag
{
	DEFAULT = 0,
	PLAYER = 1,
	ENEMY = 2,
	ENVIRONMENT = 3,
	SPAWNER = 4,
	TAG_COUNT	
};

enum Layers : uint32_t
{
	LAYER_DEFAULT = 1 << 0,
	LAYER_PLAYER = 1 << 1,
	LAYER_ENEMY = 1 << 2,
	LAYER_ENIVRONMENT = 1 << 3,
	LAYER_SPAWNER = 1 << 4,
	LAYER_TRIGGER = 1 << 5,
};

struct ObjectStats
{
	bool isAlive = false;
	int hp = IMMORTAL;
	int attack = NO_ATTACK;
	int	level = NO_LEVEL;
	uint8_t statusEffects = 0; // bitmask for status effects
};

struct ModelData
{
protected:

	// Serialization data
	DirectX::XMFLOAT3 translation;
	DirectX::XMFLOAT3 scale;
	DirectX::XMFLOAT4 rotation;
	Tag tag = Tag::DEFAULT;	
	bool hasCollider = false;
	bool hasShadow = true;

	// This will hold the collider data for each model
	// This will avoid the need to search up the hierarchy for the collider data
	std::unique_ptr<ColliderData> defaultColliderData;
	std::vector<std::unique_ptr<ColliderData>> colliderDatas;

	DirectX::XMFLOAT4X4 world = {
		1, 0, 0, 0,
		0, 1, 0, 0,
		0, 0, 1, 0,
		0, 0, 0, 1
	};
	std::weak_ptr<GltfModel> model;
	bool selected = false;
	ObjectStats stats;

	uint32_t layer = LAYER_DEFAULT;
	uint32_t mask = 0xFFFFFFFF;

	friend class GameObject;

public:
	ModelData() = default;
	ModelData(const ModelData&) = delete;            // can't copy
	ModelData& operator=(const ModelData&) = delete; // can't copy assign
	ModelData(ModelData&&) = default;                // can move
	ModelData& operator=(ModelData&&) = default;     // can move assign

	virtual ~ModelData() = default;

	// Accessors

	// Model related
	bool IsSelected() const { return selected; }
	//AABB* GetAABB() const { return aabb.get(); }
	std::shared_ptr<GltfModel> GetModel() const { return model.lock(); }

	// Transform related
	DirectX::XMFLOAT4X4& GetWorld() { return world; }
	DirectX::XMFLOAT3& GetTranslation() { return translation; }	
	DirectX::XMFLOAT4& GetRotation() { return rotation; }
	DirectX::XMFLOAT3& GetScale() { return scale; }

	void AddColliderData();

	void AddColliderData(ColliderType type);

	Tag& GetTag() { return tag; }	

	ObjectStats& GetStats() { return stats; }
	void ClearStats() { stats = ObjectStats(); }

	ColliderData& GetDefaultColliderData() { return *defaultColliderData; }

	std::vector<std::unique_ptr<ColliderData>>& GetColliderDatas() { return colliderDatas; }	

	uint32_t GetLayer() { return layer; }

	uint32_t GetMask() { return mask; }

	virtual void AABBvsCursor() 
	{
		selected = true;
	};

	virtual void AABBvsCursorRelease()
	{
		selected = false;
	}

	template<class T>
	void serialize(T& archive)
	{
		archive(translation, scale, rotation, hasCollider, tag, hasShadow, defaultColliderData, colliderDatas);
	}
};

class GameObject
{
public:
	GameObject() = default;

	virtual ~GameObject() = default;
	void Init(GameContext& gameContext, AssetManager& assetManager);
	void RestoreRuntimeData(GameContext& gameContext, AssetManager& assetManager);

	void PlaceModel(const std::string ID, Grid& grid);
	void PlaceModel(const std::string ID, const DirectX::XMFLOAT3& position);
	void Update(float deltaTime);
	void ShadowMapRender(float deltaTime);
	void Render(float deltaTime);
	void DebugUI();

	void LoadModelFromFile(const std::string& filePath);

	void HandleInput(std::string input);

	ModelData* GetModelData(const std::string& ID);

	// Do not call this function only for loading and saving the game state
	template<class T>
	void serialize(T& archive)
	{
		archive(dataInfos, datas, modelFilePaths);
	}

	void DeleteDataByID(const std::string& ID);

	// For reoganizing the data after 
	void ReorganizeDataByTags();

protected:
	GameContext* gameContext = nullptr;
	AssetManager* assetManager = nullptr;

	// Changing the main data structure check everything that uses it 
	std::vector<std::unique_ptr<ModelData>> datas;
	std::unordered_map<std::string ,int> dataInfos;

	std::unordered_map<std::string, std::string> modelFilePaths;

	// Only for debug menu

	bool changeInData = false;
	std::vector<std::string> container;
	DirectX::XMFLOAT3 location{ 0, 0, 0 };

	std::string saveFileName = " ";

	ModelData* selected = nullptr;

	int selectedDataIndex = -1;

	std::unique_ptr<ColliderRenderer> colliderRenderer;

public:

	std::vector<std::unique_ptr<ModelData>>& GetDatas() { return datas; }

	ModelData* GetSelectedData() { return selected; }

	void UnloadModelAndFilePath(const std::string& ID);
};