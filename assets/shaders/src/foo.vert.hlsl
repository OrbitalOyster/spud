cbuffer VertexUniforms : register(b0, space1)
{
	float4x4 model;
	float4x4 vp;
};

struct Input
{
	float3 Position : POSITION;
	float3 Normal : TEXCOORD1;
	float2 TexCoord : TEXCOORD2;
};

struct Output
{
	float4 Position : SV_Position;
	float2 TexCoord : TEXCOORD1;
};

Output main(Input input)
{
	Output output;
	float4x4 mvp = mul(vp, model);
	output.Position = mul(mvp, float4(input.Position, 1.0f));
	output.TexCoord = input.TexCoord;
	return output;
}
