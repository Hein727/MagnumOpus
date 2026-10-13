#include "Animator.h"

void Animator::Update(float elapsedTime)
{
	if (!isPlaying) return;

	currentTime += elapsedTime;	
	if (currentTime > duration)
	{
		if (loop)
		{
			currentTime -= duration;
		}
		else
		{
			currentTime = duration;
			isPlaying = false;
		}
	}

	if (currentClipIndex != -1)
	{
		std::vector<GltfModel::Node> animatedNodes = model->nodes;
		model->Animate(currentClipIndex, currentTime, animatedNodes);
	}
}

void Animator::Play(int clipIndex, bool loop, float blendDuration)
{
	this->loop = loop;
	isPlaying = true;
	blendDuration = blendDuration;
	currentTime = 0;
	blendTime = 0;
	currentClipIndex = clipIndex;
	duration = model->animations.at(0).duration;
}

void Animator::Play(const char* clipName, bool loop, float blendDuration)
{
	for(size_t i = 0; i < model->animations.size(); ++i)
	{
		if (model->animations[i].name == clipName)
		{
			Play(static_cast<int>(i), loop, blendDuration);
			return;
		}
	}
}