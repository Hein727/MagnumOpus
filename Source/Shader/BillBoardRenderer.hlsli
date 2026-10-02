#include "Common.hlsli"

struct Particle
{
    float3 position : POSITION;
    float size : SIZE;
    float4 color : COLOR;
};

cbuffer CAMERA_DIRECTION : register(b1)
{
    float4 camera_right;
    float4 camera_up;
}

