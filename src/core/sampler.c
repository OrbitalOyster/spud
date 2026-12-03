#include <core/sampler.h>

SDL_GPUSampler *create_sampler(SDL_GPUDevice *device) {
  SDL_GPUSampler *result = SDL_CreateGPUSampler(
      device, &(SDL_GPUSamplerCreateInfo){
                  .min_filter = SDL_GPU_FILTER_NEAREST,
                  .mag_filter = SDL_GPU_FILTER_NEAREST,
                  .mipmap_mode = SDL_GPU_SAMPLERMIPMAPMODE_NEAREST,
                  .address_mode_u = SDL_GPU_SAMPLERADDRESSMODE_REPEAT,
                  .address_mode_v = SDL_GPU_SAMPLERADDRESSMODE_REPEAT,
                  .address_mode_w = SDL_GPU_SAMPLERADDRESSMODE_REPEAT,
              });
  return result;
}
