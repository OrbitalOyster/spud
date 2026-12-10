#ifndef CONTEXT_H
#define CONTEXT_H

#include <SDL3/SDL.h>
#include <SDL3_ttf/SDL_ttf.h>
#include <core/mesh.h>
#include <core/mesh_2d.h>

struct Context {
  Uint64 ticks;
  SDL_Window *window;
  int window_width, window_height;
  SDL_GPUDevice *device;
  SDL_GPUGraphicsPipeline *pipeline;
  SDL_GPUGraphicsPipeline *pipeline_2d;
  TTF_TextEngine *text_engine;
  TTF_Font *font;
  TTF_Text *fps_label;
  SDL_GPUSampler *sampler;
  struct Camera *camera;
  SDL_GPUTexture *test_crate_texture;
  struct Mesh *test_crate_mesh;
  struct Mesh2D *test_2d_mesh;
  bool a_pressed, d_pressed, q_pressed, e_pressed;
  float my_var;
};

#endif
