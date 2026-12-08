Texture2D<float4> Texture : register(t0, space2);
SamplerState Sampler : register(s0, space2);

cbuffer FragmentUniforms : register(b0, space3)
{
    float4 tint;
    float3 camera_position;
};

struct Input
{
	float4 Position : SV_Position;
	float2 TexCoord : TEXCOORD1;
};

float4 main(Input input) : SV_Target0
{
	float4 albedo = Texture.Sample(Sampler, input.TexCoord);
	// return albedo * tint * float4(camera_position, 1.0);
	return albedo * tint;
}
