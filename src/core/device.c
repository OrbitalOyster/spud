#include <core/device.h>

#define DEBUG_MODE true
#define SHADER_FORMATS SDL_GPU_SHADERFORMAT_SPIRV | SDL_GPU_SHADERFORMAT_DXIL | SDL_GPU_SHADERFORMAT_MSL

SDL_GPUDevice *create_device() {
  SDL_GPUDevice *result = SDL_CreateGPUDevice(SHADER_FORMATS, DEBUG_MODE, nullptr);
  return result;
}
