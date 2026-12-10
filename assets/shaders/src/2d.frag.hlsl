Texture2D<float4> AtlasTexture : register(t0, space2);
SamplerState AtlasSampler      : register(s0, space2);

struct PSInput {
    float4 pos   : SV_Position;
    float2 uv    : TEXCOORD1;
};

float4 main(PSInput input) : SV_Target {
    return AtlasTexture.Sample(AtlasSampler, input.uv);
}
