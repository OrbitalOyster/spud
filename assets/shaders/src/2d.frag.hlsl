Texture2D<float4> Texture : register(t0, space2);
SamplerState Sampler : register(s0, space2);

struct Input {
	float4 pos : SV_Position;
	float2 uv : TEXCOORD1;
	float4 color : TEXCOORD2;
};

/* Temp */
static const float2 quadSize = float2(500, 200);
static const float borderWidth = 2.0f;
static const float cornerRadius = 8.0f;
static const float4 borderColor = float4(0.0f, 1.0f, 0.0f, 1.0f);

/* SDF for a rounded rectangle */
float sdRoundedBox(float2 pos, float2 halfSize, float radius) {
    /* Clamp radius to halfSize */
    radius = min(radius, min(halfSize.x, halfSize.y));
    /* Math */
    float2 q = abs(pos) - halfSize + radius;
    return min(max(q.x, q.y), 0.0) + length(max(q, 0.0)) - radius;
}

float4 addRoundedBorder(float4 pixelColor, float2 pixelUV) {
	/* Convert UVs [0..1] to centered pixel coordinates [-Size/2 .. +Size/2] */
	float2 halfSize = quadSize * 0.5;
	float2 pixelPos = (pixelUV - 0.5) * quadSize;
	/* Distance from the edge */
	float dist = sdRoundedBox(pixelPos, halfSize, cornerRadius);
	/* Alpha channel outside */
	float outerAlpha = 1.0 - smoothstep(-.5, .5, dist);
	/* Mask inside */
	float innerMask = 1.0 - smoothstep(-borderWidth - .5, -borderWidth + .5, dist);
	/* Combine everything*/
	float4 result = lerp(borderColor, pixelColor, innerMask);
	result.a *= outerAlpha;
	return result;
}

float4 main(Input input) : SV_Target {
	float4 sampled = Texture.Sample(Sampler, input.uv) * input.color;
	return addRoundedBorder(sampled, input.uv);
}
