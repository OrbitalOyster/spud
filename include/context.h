#ifndef CONTEXT_H
#define CONTEXT_H

#include "SDL3/SDL_gpu.h"
#include <SDL3/SDL.h>

struct Context {
  const char *directory;
  SDL_Window *window;
  SDL_GPUDevice *device;
  SDL_GPUGraphicsPipeline *pipeline;
  SDL_GPUBuffer *vertex_buffer;
  Uint32 vertex_buffer_size;
};

#endif
