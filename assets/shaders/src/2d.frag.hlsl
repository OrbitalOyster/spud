Texture2D<float4> Texture : register(t0, space2);
SamplerState Sampler : register(s0, space2);

struct Input {
	float4 pos : SV_Position;
	float2 uv : TEXCOORD1;
};

float4 main(Input input) : SV_Target {
    if (input.uv[0] == -1.0f && input.uv[1] == -1.0f)
        return float4(1.0, 0.0f, 0.0f, 1.0f);
    else
    	return Texture.Sample(Sampler, input.uv);
}
