Texture2D tex : register(t0);
SamplerState samp : register(s0);

struct VSOutput
{
    float4 sv_pos : SV_POSITION;
    float2 uv : TEXCOORD;
};

float4 PS(VSOutput vs_output) : SV_TARGET
{
    
    return tex.Sample(samp, vs_output.uv);
}