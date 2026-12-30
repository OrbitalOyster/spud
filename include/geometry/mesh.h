#ifndef GEOMERTY_MESH_H
#define GEOMERTY_MESH_H

#include <SDL3/SDL_gpu.h>
#include <SDL3/SDL_stdinc.h>
#include <cglm/types.h>
#include <geometry/vertex.h>

struct Mesh {
  Uint32 number_of_vertices;
  void *vertices;
  size_t vertex_size;
  SDL_GPUBuffer *vertex_buffer;
  Uint32 vertex_buffer_size;
  Uint32 number_of_indices;
  Uint32 *indices;
  SDL_GPUBuffer *index_buffer;
  Uint32 index_buffer_size;
  /* Translation, rotation, scale */
  mat4 model;
};

struct Mesh *create_mesh(SDL_GPUDevice *device,
                                        Uint32 number_of_vertices,
                                        void *vertices, Uint32 vertex_size,
                                        Uint32 number_of_indices,
                                        Uint32 *indices);

bool upload_mesh(SDL_GPUDevice *device, struct Mesh *mesh,
                         SDL_GPUTransferBuffer *transfer_buffer);

void render_mesh(SDL_GPURenderPass *render_pass, struct Mesh *mesh,
                 SDL_GPUTexture *texture, SDL_GPUSampler *sampler,
                 void *vertex_uniforms, Uint32 size_of_vertex_uniforms,
                 void *fragment_uniforms, Uint32 size_of_fragment_uniforms,
                 SDL_GPUCommandBuffer *command_buffer);

void free_mesh(SDL_GPUDevice *device, struct Mesh *mesh);

#endif
