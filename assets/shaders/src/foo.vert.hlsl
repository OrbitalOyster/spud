cbuffer VertexUniforms : register(b0, space1) {
  float4x4 model;
  float4x4 vp;
};

struct Input {
  float3 position : POSITION;
  float3 normal : TEXCOORD1;
  float2 uv : TEXCOORD2;
};

struct Output {
  float4 position : SV_Position;
  float2 uv : TEXCOORD1;
  float3 world_normal : TEXCOORD2;
};

Output main(Input input) {
  Output output;
  float4x4 mvp = mul(vp, model);
  output.position = mul(mvp, float4(input.position, 1.0f));
  output.world_normal = normalize(mul((float3x3)model, input.normal));
  output.uv = input.uv;
  return output;
}
