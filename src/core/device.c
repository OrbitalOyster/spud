#include <core/device.h>

SDL_GPUDevice *create_device() {
  SDL_GPUDevice *result = nullptr;
  SDL_GPUShaderFormat shader_formats = SDL_GPU_SHADERFORMAT_SPIRV |
                                       SDL_GPU_SHADERFORMAT_DXIL |
                                       SDL_GPU_SHADERFORMAT_MSL;
  result = SDL_CreateGPUDevice(shader_formats, true, nullptr);
  return result;
}
