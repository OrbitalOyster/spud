#ifndef CONTEXT_H
#define CONTEXT_H

#include <SDL3/SDL.h>
#include <SDL3_ttf/SDL_ttf.h>
#include <core/sprite.h>
#include <geometry/mesh.h>

struct Context {
  Uint64 ticks;
  SDL_Window *window;
  int window_width, window_height;
  SDL_GPUDevice *device;
  SDL_GPUTransferBuffer *transfer_buffer;

  SDL_GPUTextureFormat depth_format;
  SDL_GPUTextureCreateInfo *depth_texture_create_info;
  SDL_GPUTexture *depth_texture;

  SDL_GPUGraphicsPipeline *pipeline;
  SDL_GPUGraphicsPipeline *pipeline_2d;
  SDL_GPUGraphicsPipeline *pipeline_sprites;
  SDL_GPUGraphicsPipeline *pipeline_text;

  TTF_TextEngine *text_engine;
  struct Font *font1;
  struct Font *font2;
  struct Label *fps_label;
  SDL_GPUSampler *sampler;
  struct Camera *camera;
  SDL_GPUTexture *test_crate_texture;
  SDL_GPUTexture *goose_texture;
  /* Static meshes */
  struct Mesh *test_crate_mesh1;
  struct Mesh *test_crate_mesh2;

  /* Sprites */
  struct Mesh *test_2d_mesh;
  struct Sprite *goose;

  bool a_pressed, d_pressed, q_pressed, e_pressed;
  float my_var;
};

#endif
