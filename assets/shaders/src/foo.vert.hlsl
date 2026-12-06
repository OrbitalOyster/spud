cbuffer VertexUniforms : register(b0, space1)
{
    float4x4 mvp;
};

struct Input
{
	float3 Position : TEXCOORD0;
	float2 TexCoord : TEXCOORD1;
};

struct Output
{
	float4 Position : SV_Position;
	float2 TexCoord : TEXCOORD1;
};

Output main(Input input)
{
	Output output;
    output.Position = mul(mvp, float4(input.Position, 1.0f));
	output.TexCoord = input.TexCoord;
	return output;
}
