#pragma once
#include "../RenderingComponents/GltfModel.h"

class Animator
{
public:
	Animator(GltfModel* model) : model(model) {}

	void Update(float elapsedTime);
	void Play(int clipIndex, bool loop, float blendDuration = 0.1f);
	void Play(const char* clipName, bool loop, float blendDuration = 0.1f);
	void Stop() { isPlaying = false; currentTime = 0; };

private:

	int currentClipIndex = -1;
	GltfModel::Node* animationNode = nullptr;
	GltfModel* model = nullptr;
	bool isPlaying = false;
	bool loop = false;
	float currentTime = 0.0f;
	float duration = 0.0f;
	float blendTime = 0.0f;
	float blendDuration = 0.0f;
};