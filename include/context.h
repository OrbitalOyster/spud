#ifndef CONTEXT_H
#define CONTEXT_H

#include <SDL3/SDL.h>
#include <SDL3/SDL_stdinc.h>
#include <core/mesh.h>

struct Context {
  Uint64 ticks;
  SDL_Window *window;
  int window_width, window_height;
  SDL_GPUDevice *device;
  SDL_GPUGraphicsPipeline *pipeline;
  SDL_GPUSampler *sampler;
  struct Camera *camera;
  SDL_GPUTexture *crate;
  struct Mesh *mesh;
  bool a_pressed, d_pressed, q_pressed, e_pressed;
  float my_var;
};

#endif
