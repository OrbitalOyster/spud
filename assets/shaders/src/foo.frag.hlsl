Texture2D<float4> Texture : register(t0, space2);
SamplerState Sampler : register(s0, space2);

cbuffer FragmentUniforms : register(b0, space3) {
  float3 tint;
  float3 camera_position;
};

struct Input {
  float4 position : SV_Position;
  float2 uv : TEXCOORD1;
  float3 world_normal : TEXCOORD2;
};

float4 main(Input input) : SV_Target0 {
  /* Ambient lighting */
  float3 ambient = float3(0.25, 0.25, 0.25);
  /* Texel color */
  float4 albedo = Texture.Sample(Sampler, input.uv) * float4(tint, 1.0);

  float3 light_pos = float3(1.0, 1.0, 1.0);

  /* Diffuse lighting */
  float3 N = normalize(input.world_normal);
  float3 L = normalize(light_pos);
  float diffuse = saturate(dot(N, L));

  return float4(albedo.rgb * (ambient + diffuse), 1.0);
}
