Texture2D<float4> Texture : register(t0, space2);
SamplerState Sampler : register(s0, space2);

struct Input
{
	float4 Position : SV_Position;
	float4 Color : TEXCOORD1;
	float2 TexCoord : TEXCOORD2;
};

float4 main(Input input) : SV_Target0
{
	float4 albedo = Texture.Sample(Sampler, input.TexCoord);
	return  albedo * input.Color;
}
