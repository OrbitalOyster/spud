#ifndef PIPELINE_2D_H
#define PIPELINE_2D_H

#include <context.h>
#include <SDL3/SDL_gpu.h>

SDL_GPUGraphicsPipeline *create_pipeline_2d(struct Context *context,
                                         SDL_GPUShader *vertex_shader,
                                         SDL_GPUShader *fragment_shader);

#endif
