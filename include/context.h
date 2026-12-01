#ifndef CONTEXT_H
#define CONTEXT_H

#include <SDL3/SDL.h>

struct Context {
  SDL_Window *window;
  SDL_GPUDevice *device;
  SDL_GPUGraphicsPipeline *pipeline;
  SDL_GPUBuffer *vertex_buffer;
  Uint32 vertex_buffer_size;
  SDL_GPUTexture *bricks;
};

#endif
