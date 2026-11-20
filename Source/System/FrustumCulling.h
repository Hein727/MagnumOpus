#pragma once
#include "../LevelEditor/CameraControl.h"
#include "../HitCheck/ColliderData.h"
#include <DirectXMath.h>
#include <DirectXCollision.h>

class FrustumCulling
{
public:
	static FrustumCulling& GetInstance()
	{
		static FrustumCulling instance;
		return instance;
	}

	// Call this in the framework before update
	// If there're multiple cameras, you can switch the camera using this
	void SetCamera(camera_controls* camera) { cam = camera; }

	~FrustumCulling() = default;
	void Update(float elapsedTime);
	bool IsInsideFrustum(const ColliderData* data) const;

private:
	FrustumCulling() {};
	camera_controls* cam = nullptr;
	DirectX::BoundingFrustum frustum;
};