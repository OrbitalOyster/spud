Texture2D<float4> Texture : register(t0, space2);
SamplerState Sampler : register(s0, space2);

cbuffer FragmentUniforms : register(b0, space3) {
  float border_width;
  uint border_color;
  float corner_radius;
};

struct Input {
  float4 pos : SV_Position;
  float2 uv : TEXCOORD1;
  float4 color : TEXCOORD2;
};

/* HLSL has no uint8 type */
float4 uint_to_float4(uint n) {
  float r = float(n & 0xFF);
  float g = float((n >> 8) & 0xFF);
  float b = float((n >> 16) & 0xFF);
  float a = float((n >> 24) & 0xFF);
  return float4(r, g, b, a) / 255.0;
}

/* Math */
float2 get_quad_size_in_px(float2 uv) {
  float2 uv_per_pixel = fwidth(uv);
  return 1.0 / uv_per_pixel;
}

/* SDF for a rounded rectangle */
float sdf_rounded_quad(float2 pos, float2 half_size, float radius) {
  /* Clamp radius to half_size */
  radius = min(radius, min(half_size.x, half_size.y));
  /* Math */
  float2 q = abs(pos) - half_size + radius;
  return min(max(q.x, q.y), 0.0) + length(max(q, 0.0)) - radius;
}

float4 add_rounded_border(float4 pixel_color, float2 pixel_uv) {
  /* Convert UVs [0..1] to centered pixel coordinates [-Size/2 .. +Size/2] */
  float2 quad_size = get_quad_size_in_px(pixel_uv);
  float2 half_size = quad_size * 0.5;
  float2 pixel_pos = (pixel_uv - 0.5) * quad_size;
  /* Distance from the edge */
  float dist = sdf_rounded_quad(pixel_pos, half_size, corner_radius);
  /* Alpha channel outside */
  float outer_alpha = 1.0 - smoothstep(-.5, .5, dist);
  /* Mask inside */
  float inner_mask =
      1.0 - smoothstep(-border_width - .5, -border_width + .5, dist);
  /* Combine everything */
  float4 result = lerp(uint_to_float4(border_color), pixel_color, inner_mask);
  result.a *= outer_alpha;
  return result;
}

float4 main(Input input) : SV_Target {
  float4 sampled = Texture.Sample(Sampler, input.uv) * input.color;
  return add_rounded_border(sampled, input.uv);
}
