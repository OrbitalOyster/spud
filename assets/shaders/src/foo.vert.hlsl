struct Input
{
	float3 Position : TEXCOORD0;
	float4 Color : TEXCOORD1;
	float2 TexCoord : TEXCOORD2;
};

struct Output
{
	float4 Position : SV_Position;
	float4 Color : TEXCOORD1;
	float2 TexCoord : TEXCOORD2;
};

Output main(Input input)
{
	Output output;

	float4x4 mvp = float4x4(
		1.0f, 0.0f, 0.0f, 0.0f,
		0.0f, 1.0f, 0.0f, 0.0f,
		0.0f, 0.0f, 1.0f, 0.0f,
		0.0f, 0.0f, 0.0f, 1.0f
	);

	/* output.Position = float4(input.Position, 1.0f); */

    output.Position = mul(float4(input.Position, 1.0f), mvp);

	output.Color = input.Color;
	output.TexCoord = input.TexCoord;
	return output;
}
