Texture2D<float4> Texture : register(t0, space2);
SamplerState Sampler : register(s0, space2);

struct Input {
	float4 pos : SV_Position;
	float2 uv : TEXCOORD1;
	float4 color : TEXCOORD2;
};

float4 main(Input input) : SV_Target {
	// return Texture.Sample(Sampler, input.uv) * input.color;
	if (input.uv[0] == -1.0f && input.uv[1] == -1.0f)
		return input.color;
	else {
		float distance = Texture.Sample(Sampler, input.uv).a;
		// float smoothing = fwidth(distance);
		float smoothing = clamp(fwidth(distance), 0.001, 0.05);
		float alpha = smoothstep(0.5 - smoothing, 0.5 + smoothing, distance);
		return float4(input.color.rgb, input.color.a * alpha);
	}
}
