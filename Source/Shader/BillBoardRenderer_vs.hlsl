#include "BillBoardRenderer.hlsli"

StructuredBuffer<Particle> particles : register(t0);

struct VS_OUT
{
    float4 position : SV_Position;
    float2 texcoord : TEXCOORD;
    float4 color : COLOR;
};

VS_OUT VS(uint vertexID: SV_VertexID)
{
    VS_OUT vout;
    
    uint particleId = vertexID / 4;
    uint cornerId = vertexID % 4;   
    
    Particle particle = particles[particleId];
    
    float2 offsets[4] =
    {
        float2(-1, 1),
        float2(1, 1),
        float2(-1, -1),
        float2(1, -1)
    };
    
    float2 uv[4] =
    {
        float2(0, 0),
        float2(1, 0),
        float2(0, 1),
        float2(1, 1)
    };

    float3 worldPosition = particle.position + camera_right.xyz * offsets[cornerId].x * particle.size + camera_up.xyz * offsets[cornerId].y * particle.size;
    
    vout.position = mul(float4(worldPosition, 1.0f), view_projection);
    
    vout.texcoord = uv[cornerId];
    vout.color = particle.color;
    
    return vout;
    
}