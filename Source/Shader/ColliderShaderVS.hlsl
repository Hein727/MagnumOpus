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
};

struct VS_IN
{
    float3 pos : POSITION;
    float side : TEXCOORD;
};

struct VS_OUT
{
    float4 pos : SV_Position;
};

VS_OUT main(VS_IN vin)
{
    float3 local;
    if(type == 1)
        local = vin.pos * extents;
    else
    {
        local = vin.pos * radius * float3(0, vin.side * halfCyl, 0);
        local = vin.pos * radius;
        local.y += vin.side * halfCyl;
    }
    
    VS_OUT vout;    
    vout.pos = mul(mul(float4(local, 1), world), view_projection);
    
    return vout;
}