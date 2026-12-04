#ifndef CONTEXT_H
#define CONTEXT_H

#include <SDL3/SDL.h>
#include <SDL3/SDL_stdinc.h>
#include <core/mesh.h>

struct Context {
  Uint64 ticks;
  SDL_Window *window;
  SDL_GPUDevice *device;
  SDL_GPUGraphicsPipeline *pipeline;
  SDL_GPUSampler *sampler;
  SDL_GPUTexture *bricks;
  struct Mesh mesh;
  float my_var;
};

#endif
