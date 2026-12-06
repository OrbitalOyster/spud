#ifndef MESH_H
#define MESH_H

#include "cglm/types.h"
#include <SDL3/SDL_gpu.h>
#include <SDL3/SDL_stdinc.h>
#include <core/vertex.h>

struct Mesh {
  Uint32 number_of_vertices;
  struct Vertex *vertices;
  SDL_GPUBuffer *vertex_buffer;
  Uint32 number_of_indices;
  Uint32 *indices;
  SDL_GPUBuffer *index_buffer;
  /* Translation, rotation, scale */
  mat4 model;
};

void upload_mesh(SDL_GPUDevice *device, struct Mesh *mesh);
void free_mesh(SDL_GPUDevice *device, struct Mesh *mesh);

#endif
