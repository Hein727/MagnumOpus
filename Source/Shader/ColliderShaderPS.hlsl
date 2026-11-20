#include "Common.hlsli"

cbuffer ColliderCB : register(b1)
{
    row_major float4x4 world;
    float4 color;
    float3 extents;
    float radius;
    float halfCyl;
    int type;
    float2 pad;
}

float4 main() : SV_Target
{
    return color;
}   