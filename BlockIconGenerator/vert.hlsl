cbuffer uniforms
{
    
};

struct VS_INPUT
{
    float2 uv : TEXCOORD0;
};

struct VS_OUTPUT
{
    float2 uv : TEXCOORD0;
};

VS_OUTPUT main(VS_INPUT input)
{
    VS_OUTPUT output;

    output.uv = input.uv;
    
    return output;
}