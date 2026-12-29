#ifndef SPRITE_H
#define SPRITE_H

#include <SDL3/SDL_gpu.h>
#include <geometry/vertex_2d.h>

struct Sprite {
  // Uint32 number_of_vertices; * 6 *
  struct Vertex2D vertices[4];
  SDL_GPUBuffer *vertex_buffer;
  // Uint32 vertex_buffer_size;
  // Uint32 number_of_indices; * 6 *
  Uint32 indices[6];
  SDL_GPUBuffer *index_buffer;
  // Uint32 index_buffer_size;
  /* Translation, rotation, scale */
  // mat4 model;
  SDL_GPUTexture *texture;
};

struct Sprite *create_sprite(SDL_GPUDevice *device,
                             SDL_GPUTransferBuffer *transfer_buffer,
                             SDL_GPUTexture *texture);

void render_sprite(struct Sprite *sprite, SDL_GPURenderPass *render_pass,
                   SDL_GPUSampler *sampler,
                   SDL_GPUCommandBuffer *command_buffer, float target_width,
                   float target_height, float x, float y);

#endif
