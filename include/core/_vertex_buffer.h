#ifndef VERTEX_BUFFER_H
#define VERTEX_BUFFER_H

#include <SDL3/SDL_gpu.h>
#include <geometry/vertex.h>

SDL_GPUBuffer *create_vertex_buffer(SDL_GPUDevice *device,
                                    struct Vertex *vertices,
                                    Uint32 number_of_vertices);

#endif
