cbuffer Matrices : register(b0)
{
    float4x4 mvp;
};

struct VSInput
{
    float3 pos : POSITION;
    float3 normal : NORMAL;
    float2 uv : TEXCOORD;
};

struct VSOutput
{
    float4 sv_pos : SV_POSITION;
    float2 uv : TEXCOORD;
};

VSOutput VS(VSInput input)
{
    VSOutput o;
    o.uv = input.uv;
    o.sv_pos = mul(float4(input.pos, 1.0), mvp);
    
    return o;
}