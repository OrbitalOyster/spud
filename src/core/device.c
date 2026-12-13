#include <core/device.h>

SDL_GPUDevice *create_device() {
  SDL_GPUDevice *result = SDL_CreateGPUDevice(SHADER_FORMATS, DEBUG_MODE, nullptr);
  return result;
}
