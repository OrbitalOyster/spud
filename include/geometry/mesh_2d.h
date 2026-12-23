#ifndef GEOMERTY_MESH_2D_H
#define GEOMERTY_MESH_2D_H

#include <SDL3/SDL_gpu.h>
#include <SDL3/SDL_stdinc.h>
#include <cglm/types.h>
#include <geometry/vertex_2d.h>

struct Mesh2D {
  Uint32 number_of_vertices;
  struct Vertex2D *vertices;
  SDL_GPUBuffer *vertex_buffer;
  Uint32 vertex_buffer_size;
  Uint32 number_of_indices;
  Uint32 *indices;
  SDL_GPUBuffer *index_buffer;
  Uint32 index_buffer_size;
  /* Translation, rotation, scale */
  mat4 model;
};

struct Mesh2D *create_mesh_2d(SDL_GPUDevice *device, Uint32 number_of_vertices,
                              struct Vertex2D *vertices,
                              Uint32 number_of_indices, Uint32 *indices);
bool upload_mesh_2d(SDL_GPUDevice *device, struct Mesh2D *mesh,
                    SDL_GPUTransferBuffer *transfer_buffer);
void free_mesh_2d(SDL_GPUDevice *device, struct Mesh2D *mesh);

#endif
