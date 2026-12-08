#include "GameObject.h"
#include "SubsystemsManager.h"
#include "imgui.h"
#include "imgui_internal.h"
#include "../Imgui/src/ImGuizmo.h"
#include "Scene.h"
#include "FrustumCulling.h"
#include <filesystem>
#include <fstream>
#include <sstream>
#include <algorithm>
#include <cctype>


void ModelData::AddColliderData(ColliderType type)
{
	std::unique_ptr<ColliderData> colliderData = std::make_unique<ColliderData>();
	
	colliderData->colliderType = ColliderType::BOX;
	colliderData->worldMatrix = world;
	colliderData->min = model.lock()->minPos;
	colliderData->max = model.lock()->maxPos;
	colliderData->CalculateRenderValues();

	colliderDatas.push_back(std::move(colliderData));
}

void ModelData::AddColliderData()
{
	std::unique_ptr<ColliderData> colliderData = std::make_unique<ColliderData>();

	colliderData->colliderType = ColliderType::BOX;
	colliderData->worldMatrix = world;
	colliderData->min = model.lock()->minPos;
	colliderData->max = model.lock()->maxPos;
	colliderData->CalculateRenderValues(); // also calculates center and extents call it just in case 

	defaultColliderData = std::move(colliderData);	
}

////////////////////////////////////////////////////////////////////////////

void GameObject::Init(GameContext& gameContext, AssetManager& assetManager)
{
	this->gameContext = &gameContext;
	this->assetManager = &assetManager;

	colliderRenderer = std::make_unique<ColliderRenderer>(gameContext);
}

void GameObject::RestoreRuntimeData(GameContext& gameContext, AssetManager& assetManager)
{
	this->gameContext = &gameContext;
	this->assetManager = &assetManager;

	for (auto& [fileName, filePath] : modelFilePaths)
	{
		assetManager.loadModel(gameContext,
			filePath);
	}
	for (auto& [id, index] : dataInfos)
	{
		if (index < 0 || static_cast<size_t>(index) >= datas.size())
			continue;

		std::string ID = id;
		const size_t separator = ID.find_last_of('_');

		if (separator != std::string::npos &&
			separator + 1 < ID.size() &&
			std::all_of(ID.begin() + separator + 1, ID.end(), [](unsigned char character)
				{
					return std::isdigit(character);
				}))
		{
			ID.erase(separator);
		}

		auto& data = datas[index];

		auto model = assetManager.GetModel(ID);

		if (model == nullptr)
		{
			OutputDebugStringA(("Model with ID: " + ID + " not found in AssetManager.\n").c_str());
		}

		data->model = model;

		SubsystemsManager::GetInstance().InvokerSystem(*data);	
	}

	changeInData = true;
}

void GameObject::LoadModelFromFile(const std::string& filePath)
{
	std::filesystem::path path(filePath);
	std::string modelName;
	modelName = path.filename().string().c_str();	
	if (assetManager->GetModel(modelName) == nullptr)
	{
		assetManager->loadModel(*gameContext, filePath); 
	}
}

void GameObject::PlaceModel(const std::string ID, Grid& grid)
{
	ModelData modelData;
	DirectX::XMMATRIX M = DirectX::XMMatrixIdentity();
	location = grid.GetCurrentCellLocation();
	DirectX::XMFLOAT3 translation = location;
	modelData.translation = translation;
	modelData.scale = { 1, 1, 1 };
	modelData.rotation = { 0, 0, 0, 0 };
	modelData.world = {
		1, 0, 0, 0,
		0, 1, 0, 0,
		0, 0, 1, 0,
		location.x, location.y, location.z, 1
	};
	modelData.hasCollider = true;

	auto model = assetManager->GetModel(ID);
	if (model != nullptr)
	{
		modelData.model = model;
		modelData.AddColliderData();
		std::string newID = ID;
		int count = 1;
		while (dataInfos.contains(newID))
		{
			newID = ID + "_" + std::to_string(count);
			count++;
		}

		std::unique_ptr<ModelData> modelDataPtr = std::make_unique<ModelData>(std::move(modelData));	

		datas.push_back(std::move(modelDataPtr));

		int index = static_cast<int>(datas.size()) - 1;	

		dataInfos.emplace(newID, index);

		changeInData = true;
	}
}

void GameObject::PlaceModel(const std::string ID, const DirectX::XMFLOAT3& position)
{
	ModelData modelData;
	DirectX::XMMATRIX M = DirectX::XMMatrixIdentity();
	/*modelData.colliderData->colliderType = ColliderType::BOX;*/
	DirectX::XMFLOAT3 translation = position;
	modelData.translation = translation;
	modelData.scale = { 1, 1, 1 };
	modelData.rotation = { 0, 0, 0, 0 };
	modelData.world = {
		1, 0, 0, 0,
		0, 1, 0, 0,
		0, 0, 1, 0,
		position.x, position.y, position.z, 1
	};
	modelData.hasCollider = true;

	auto model = assetManager->GetModel(ID);
	if (model != nullptr)
	{
		modelData.model = model;
		/*ColliderSetting(modelData);*/
		std::string newID = ID;
		int count = 1;
		while (dataInfos.contains(newID))
		{
			newID = ID + "_" + std::to_string(count);
			count++;
		}

		std::unique_ptr<ModelData> modelDataPtr = std::make_unique<ModelData>(std::move(modelData));

		datas.push_back(std::move(modelDataPtr));

		int index = static_cast<int>(datas.size()) - 1;

		dataInfos.emplace(newID, index);

		changeInData = true;
	}
}

void GameObject::Update(float deltaTime)
{	
	for (auto& data : datas)
	{
		DirectX::XMMATRIX S{ DirectX::XMMatrixScaling(data->scale.x, data->scale.y, data->scale.z) };
		DirectX::XMMATRIX R = DirectX::XMMatrixRotationQuaternion(
			DirectX::XMQuaternionNormalize(DirectX::XMLoadFloat4(&data->rotation)));
		DirectX::XMMATRIX T{ DirectX::XMMatrixTranslation(data->translation.x, data->translation.y, data->translation.z) };
		DirectX::XMMATRIX W = S * R * T;
		DirectX::XMStoreFloat4x4(&data->world, W);
		
		// Update the collider ? 

		data->defaultColliderData->worldMatrix = data->world;

		if (data->colliderDatas.size() > 0)
		{
			for (auto& colliderData : data->colliderDatas)
			{
				colliderData->worldMatrix = data->world;
			}	
		}
	}
}

void GameObject::ShadowMapRender(float deltaTime)
{
	for (auto& data : datas)
	{
		if (!data->hasShadow) continue;

		if (auto modelPtr = data->model.lock())
		{
			modelPtr->Render(data->world);
		}
	}
}

void GameObject::Render(float deltaTime)
{
	for (auto& data : datas)
	{
		auto modelPtr = data->model.lock();

		if (modelPtr)
		{
			if(FrustumCulling::GetInstance().IsInsideFrustum(data->defaultColliderData.get()))
			{
				modelPtr->Render(data->world);
				colliderRenderer->Begin();
				colliderRenderer->Draw(data->colliderDatas);
				colliderRenderer->End();
			}
		}
	}
}

inline void GetID(const std::unordered_map<std::string, int>& dataInfos, std::vector<std::string>& container)
{
	container.resize(dataInfos.size());
	for (const auto& [id, index] : dataInfos)
	{
		container[index] = id;
	}
}

inline void CheckForSelectedModel(const std::vector<std::unique_ptr<ModelData>>& datas, int& selectedDataIndex)
{
	for (size_t i = 0; i < datas.size(); ++i)
	{
		if (datas[i]->IsSelected())
		{
			selectedDataIndex = static_cast<int>(i);
			break;
		}
	}
}

void GameObject::DebugUI()
{
	static ImGuizmo::OPERATION currentGizmoOperation = ImGuizmo::TRANSLATE;

	if (changeInData)
	{
		changeInData = false;
		GetID(dataInfos, container);
	}

	if(selected == nullptr) CheckForSelectedModel(datas, selectedDataIndex);
	std::string selectedID = selectedDataIndex >= 0 ? container[selectedDataIndex] : "None";
	if (!datas.empty() && selectedDataIndex >= 0)
	{
		int index = dataInfos[selectedID];
		selected = datas[index].get();
	}

	if (gameContext->input.mouseControl.GetRightButtonPressed() && !(::GetAsyncKeyState(VK_LMENU) & 0x8000))
	{
		if (selected != nullptr)
		{
			selected->AABBvsCursorRelease();
			selected = nullptr;
			selectedDataIndex = -1;
		}
	}

	if (ImGui::Begin("TestScene Debug UI"))
	{
		ImGui::Text("ImGui Version: %s", IMGUI_VERSION);

		if (!datas.empty())
		{
			for (auto& data : datas)
			{
				int index = &data - &datas[0];
				if (ImGui::TreeNode(container[index].c_str()))
				{
					ImGui::DragFloat3("Translation", &data->translation.x, 0.1f);
					ImGui::DragFloat3("Rotation", &data->rotation.x, 0.1f);
					ImGui::DragFloat3("Scale", &data->scale.x, 0.1f);

					if (auto model = data->model.lock())
					{
						//ImGui::Checkbox("Render AABB", &data->aabb->renderBoundingBox);
						ImGui::Checkbox("Has Shadow", &data->hasShadow);
					}
					if (ImGui::Button("Delete Model"))
					{
						DeleteDataByID(container[index].c_str());
					}

					const char* tagNames[] = { "Default", "Player", "Enemy", "Environment" , "Spawner" };

					int currentTagIndex = static_cast<int>(data->tag);	

					if (ImGui::Combo("Tag", &currentTagIndex, tagNames, IM_ARRAYSIZE(tagNames)))
					{
						SubsystemsManager::GetInstance().DeletionSystem(*data);
						data->tag = static_cast<Tag>(currentTagIndex);
						SubsystemsManager::GetInstance().InvokerSystem(*data);
					}

					ImGui::TreePop();
				}
			}
		}
	}
	ImGui::End();
	

	if (ImGui::Begin("Selected Model"))
	{
		ImGuizmo::SetOrthographic(false);
		ImGuizmo::SetDrawlist(ImGui::GetForegroundDrawList());
		ImGuizmo::SetRect(0, 0,
			SCREEN_WIDTH, SCREEN_HEIGHT);

		if (::GetAsyncKeyState('W') & 0x8000)
			currentGizmoOperation = ImGuizmo::TRANSLATE;

		if (::GetAsyncKeyState('E') & 0x8000)
			currentGizmoOperation = ImGuizmo::ROTATE;

		if (::GetAsyncKeyState('R') & 0x8000)
			currentGizmoOperation = ImGuizmo::SCALE;

		auto& view = gameContext->input.cameraControls.get_view();
		auto& projection = gameContext->input.cameraControls.get_projection();

		DirectX::XMMATRIX Proj = DirectX::XMLoadFloat4x4(&projection);

		if (!datas.empty())
		{
			if (selected == nullptr)
			{
				ImGui::End();
				return;
			}

			ImGuizmo::SetGizmoSizeClipSpace(0.2f);

			if (ImGuizmo::Manipulate(
				&view._11, &projection._11,
				currentGizmoOperation, ImGuizmo::LOCAL,
				&selected->world._11))
			{
				DirectX::XMVECTOR s, r, t;
				if (DirectX::XMMatrixDecompose(&s, &r, &t, DirectX::XMLoadFloat4x4(&selected->world)))
				{
					DirectX::XMStoreFloat3(&selected->scale, s);
					DirectX::XMStoreFloat4(&selected->rotation, r);
					DirectX::XMStoreFloat3(&selected->translation, t);
				}
			}

			ImGui::Text("Selected Model ID: %s", selectedID.c_str());
			ImGui::DragFloat3("Translation", &selected->translation.x, 0.1f);
			ImGui::DragFloat3("Rotation", &selected->rotation.x, 0.1f);
			ImGui::DragFloat3("Scale", &selected->scale.x, 0.1f);

			static const char* names[] =
			{
				"None", "Box", "Sphere", "Capsule", "Oriented Box"
			};

			static int i = 0;

			ImGui::Combo("Collider Type", &i, names, IM_ARRAYSIZE(names));

			if (ImGui::Button("+ Add Collider"))
			{
				ColliderType type = static_cast<ColliderType>(i);
				selected->AddColliderData(type);
			}
			

			ImGui::Separator();

			auto& cols = selected->colliderDatas;

			for (int i = 0; i < static_cast<int>(cols.size()); ++i)
			{
				ImGui::PushID(i);

				ColliderData& c = *cols[i];
				bool changed = false;

				static const char* names[] =
				{
					"None", "Box", "Sphere", "Capsule", "Oriented Box"
				};

				int t = c.colliderType;

				if (ImGui::Combo("Type", &t, names, IM_ARRAYSIZE(names)))
				{
					c.colliderType = t;
					changed = true;
				}

				using namespace DirectX;

				if (c.colliderType == BOX || c.colliderType == ORIENTED_BOX)
				{
					XMFLOAT3 center
					{
						(c.min.x + c.max.x) * 0.5f,
						(c.min.y + c.max.y) * 0.5f,
						(c.min.z + c.max.z) * 0.5f
					};

					XMFLOAT3 size
					{
						c.max.x - c.min.x,
						c.max.y - c.min.y,
						c.max.z - c.min.z
					};

					bool edited = false;

					edited |= ImGui::DragFloat3("Center", &center.x, 0.05f);
					edited |= ImGui::DragFloat3("Size", &size.x, 0.05f, 0.001f, 1000.0f);

					if (edited)
					{
						c.min =
						{
							center.x - size.x * 0.5f,
							center.y - size.y * 0.5f,
							center.z - size.z * 0.5f
						};

						c.max =
						{
							center.x + size.x * 0.5f,
							center.y + size.y * 0.5f,
							center.z + size.z * 0.5f
						};

						changed = true;
					}
				}
				else if (c.colliderType == SPHERE)
				{
					XMFLOAT3 center
					{
						(c.min.x + c.max.x) * 0.5f,
						(c.min.y + c.max.y) * 0.5f,
						(c.min.z + c.max.z) * 0.5f
					};

					if (ImGui::DragFloat3("Center", &center.x, 0.05f))
					{
						c.min = c.max = center;
						changed = true;
					}

					changed |= ImGui::DragFloat(
						"Radius", &c.radius, 0.05f, 0.001f, 1000.0f);
				}
				else if (c.colliderType == CAPSULE)
				{
					changed |= ImGui::DragFloat(
						"Radius", &c.radius, 0.05f, 0.001f, 1000.0f);

					changed |= ImGui::DragFloat(
						"Height", &c.height, 0.05f, c.radius * 2.0f, 1000.0f);
				}

				if (changed)
					c.edited = true;

				if (ImGui::Button("Remove"))
				{
					cols.erase(cols.begin() + i);
					ImGui::PopID();
					break;
				}

				ImGui::PopID();
			}
		}
	}
	ImGui::End();
}

void GameObject::DeleteDataByID(const std::string& ID)
{
	auto it = dataInfos.find(ID);

	if(it == dataInfos.end())
		return;

	int index = it->second;

	std::string lastID;
	for(auto& [id, idx] : dataInfos)
	{
		if(idx == datas.size() - 1)
		{
			lastID = id;
			break;
		}
	}

	dataInfos.erase(it);

	std::swap(datas[index], datas.back());
	datas.pop_back();

	if (lastID != ID)
	{
		dataInfos[lastID] = index;
	}

	changeInData = true;

	selectedDataIndex = -1;
	selected = nullptr;
}

void GameObject::HandleInput(std::string input)
{
	std::filesystem::path path(input);

	std::string modelName;
	modelName = path.filename().string();	

	for(auto& filePath : modelFilePaths)
	{
		if(filePath.first == modelName)
		{
			assetManager->loadModel(*gameContext, input);
			return;
		}
	}	

	modelFilePaths.emplace(modelName, input);

	LoadModelFromFile(input);
}

void GameObject::UnloadModelAndFilePath(const std::string& ID)
{
	auto it = dataInfos.find(ID);	

	std::string modelID = ID + ".gltf";

	auto path = modelFilePaths.find(modelID);	

	assetManager->UnloadModel(ID);

	if(it != dataInfos.end())
	{
		dataInfos.erase(it);
	}

	if(path != modelFilePaths.end())
	{
		modelFilePaths.erase(path);
	}
}

ModelData* GameObject::GetModelData(const std::string& ID)
{
	auto it = dataInfos.find(ID);
	if(it == dataInfos.end())
	{
		throw std::runtime_error("ModelData with ID " + ID + " not found.");
	}
	int index = it->second;
	return datas[index].get();
}	

void GameObject::ReorganizeDataByTags()
{
	for (auto& data : datas)
	{
		SubsystemsManager::GetInstance().InvokerSystem(*data);	
	}
}