#ifndef DEVICE_H
#define DEVICE_H

#include <SDL3/SDL_gpu.h>

constexpr bool DEBUG_MODE = true;
constexpr unsigned int SHADER_FORMATS = SDL_GPU_SHADERFORMAT_SPIRV |
                                        SDL_GPU_SHADERFORMAT_DXIL |
                                        SDL_GPU_SHADERFORMAT_MSL;

SDL_GPUDevice *create_device();

#endif
