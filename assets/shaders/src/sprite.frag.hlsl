Texture2D<float4> Texture : register(t0, space2);
SamplerState Sampler : register(s0, space2);

struct Input {
  float4 pos : SV_Position;
  float2 uv : TEXCOORD1;
  float4 color : TEXCOORD2;
};

float4 main(Input input) : SV_Target {
  return Texture.Sample(Sampler, input.uv) * input.color;
}
