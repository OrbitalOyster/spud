#ifndef GEOMERTY_VERTEX_2D_H
#define GEOMERTY_VERTEX_2D_H

#include <SDL3/SDL_gpu.h>
#include <SDL3/SDL_stdinc.h>

/* 2D vertex for sprites and fonts */
struct Vertex2D {
  float x, y;
  float u, v;       /* Texture coordinates */
  Uint8 r, g, b, a; /* Tint */
};

constexpr int NUMBER_OF_VERTEX_2D_BUFFERS = 1;
constexpr int NUMBER_OF_VERTEX_2D_ATTRIBUTES = 3;

/* Vertex attributes */
constexpr SDL_GPUVertexAttribute
    VERTEX_2D_ATTRIBUTES[NUMBER_OF_VERTEX_2D_ATTRIBUTES] = {
        /* Position */
        {
            .location = 0,
            .buffer_slot = 0,
            .format = SDL_GPU_VERTEXELEMENTFORMAT_FLOAT2,
            .offset = 0,
        },
        /* Texture */
        {
            .location = 1,
            .buffer_slot = 0,
            .format = SDL_GPU_VERTEXELEMENTFORMAT_FLOAT2,
            .offset = sizeof(float) * 2,
        },
        /* Color */
        {
            .location = 2,
            .buffer_slot = 0,
            .format = SDL_GPU_VERTEXELEMENTFORMAT_UBYTE4_NORM,
            .offset = sizeof(float) * 4,
        },
};

#endif
