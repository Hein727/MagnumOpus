#pragma once
#include "../System/GameContext.h"
#include "../System/GameObject.h"
#include <DirectXMath.h>

class HitBoxEditor
{
public :
	HitBoxEditor(GameContext& gameContext, GameObject& gameObject) : gameContext(gameContext), gameObject(gameObject) {};
	~HitBoxEditor() = default;

	

private :

	GameContext& gameContext;
	GameObject& gameObject;
};