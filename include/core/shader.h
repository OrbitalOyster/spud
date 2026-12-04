#ifndef SHADER_H
#define SHADER_H

#include <SDL3/SDL_gpu.h>

SDL_GPUShader *load_shader(SDL_GPUDevice *device, char *filename,
                           Uint32 number_of_samplers,
                           Uint32 number_of_uniform_buffers);

#endif
