Texture2D tex : register(t0);
SamplerState samp : register(s0);

cbuffer Uniforms : register(b0)
{
    
};

struct PS_INPUT
{
    float2 uv : TEXCOORD0;
};

#define lightDir float3(0.0f, -1.0f, 0.1f)
#define ambientLighting float(0.2f)
#define GAMMA 2.2f

#define UPAXIS float3(0.0f, 1.0f, 0.0f)
#define LEFTAXIS float3(1.0f, 0.0f, 0.0f)
#define FRONTAXIS float3(0.0f, 0.0f, 1.0f)

float4 main(PS_INPUT input) : SV_TARGET
{
    float2 uv = input.uv;
    
    
    float3 color = float3(1.0f, 0.0f, 0.0f);
    color = pow(color, 1.0 / GAMMA);
    
    
    return float4(color.rgb, 1.0f);
}