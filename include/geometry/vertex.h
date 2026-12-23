#ifndef GEOMERTY_VERTEX_H
#define GEOMERTY_VERTEX_H

#include <SDL3/SDL_gpu.h>

/* Regular 3D vertex */
struct Vertex {
  float x, y, z;    /* Position */
  float nx, ny, nz; /* Normal */
  float u, v;       /* Texture coordinates */
};

constexpr int NUMBER_OF_VERTEX_BUFFERS = 1;
constexpr int NUMBER_OF_VERTEX_ATTRIBUTES = 3;

/* Vertex attributes */
constexpr SDL_GPUVertexAttribute
    VERTEX_ATTRIBUTES[NUMBER_OF_VERTEX_ATTRIBUTES] = {
        /* Position */
        {
            .location = 0,
            .buffer_slot = 0,
            .format = SDL_GPU_VERTEXELEMENTFORMAT_FLOAT3,
            .offset = 0,
        },
        /* Normal */
        {
            .location = 1,
            .buffer_slot = 0,
            .format = SDL_GPU_VERTEXELEMENTFORMAT_FLOAT3,
            .offset = sizeof(float) * 3,
        },
        /* Texture */
        {
            .location = 2,
            .buffer_slot = 0,
            .format = SDL_GPU_VERTEXELEMENTFORMAT_FLOAT2,
            .offset = sizeof(float) * 3 + sizeof(float) * 3,
        },
};

#endif
