#ifndef CONTEXT_H
#define CONTEXT_H

#include <SDL3/SDL.h>
#include "core/mesh.h"

struct Context {
  SDL_Window *window;
  SDL_GPUDevice *device;
  SDL_GPUGraphicsPipeline *pipeline;
  SDL_GPUSampler *sampler;
  SDL_GPUTexture *bricks;
  struct Mesh mesh;
};

#endif
