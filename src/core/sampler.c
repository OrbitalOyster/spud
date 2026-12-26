#include <core/sampler.h>

SDL_GPUSampler *create_sampler(SDL_GPUDevice *device) {
  SDL_GPUSampler *result = SDL_CreateGPUSampler(
      device, &(SDL_GPUSamplerCreateInfo){
                  .min_filter = SDL_GPU_FILTER_LINEAR,
                  .mag_filter = SDL_GPU_FILTER_LINEAR,
                  // .mipmap_mode = SDL_GPU_SAMPLERMIPMAPMODE_NEAREST,
                  .address_mode_u = SDL_GPU_SAMPLERADDRESSMODE_CLAMP_TO_EDGE,
                  .address_mode_v = SDL_GPU_SAMPLERADDRESSMODE_CLAMP_TO_EDGE,
                  .address_mode_w = SDL_GPU_SAMPLERADDRESSMODE_CLAMP_TO_EDGE,
              });
  return result;
}
