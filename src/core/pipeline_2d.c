#include "SDL3/SDL_gpu.h"
#include <core/pipeline_2d.h>

#define NUMBER_OF_VERTEX_2D_BUFFERS 1
#define NUMBER_OF_VERTEX_2D_ATTRIBUTES 2

/* Vertex attributes */
const SDL_GPUVertexAttribute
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
};

/* Blending */
const SDL_GPUColorTargetBlendState BLEND_STATE_2D = {
    .enable_blend = true,
    .color_blend_op = SDL_GPU_BLENDOP_ADD,
    .alpha_blend_op = SDL_GPU_BLENDOP_ADD,
    .src_color_blendfactor = SDL_GPU_BLENDFACTOR_SRC_ALPHA,
    .dst_color_blendfactor = SDL_GPU_BLENDFACTOR_ONE_MINUS_SRC_ALPHA,
    .src_alpha_blendfactor = SDL_GPU_BLENDFACTOR_SRC_ALPHA,
    .dst_alpha_blendfactor = SDL_GPU_BLENDFACTOR_ONE_MINUS_SRC_ALPHA,
};

SDL_GPUGraphicsPipeline *create_pipeline_2d(struct Context *context,
                                            SDL_GPUShader *vertex_shader,
                                            SDL_GPUShader *fragment_shader) {
  /* Pipeline parameters */
  SDL_GPUGraphicsPipelineCreateInfo pipeline_create_info = {
      .vertex_shader = vertex_shader,
      .fragment_shader = fragment_shader,
      .vertex_input_state =
          {
              .num_vertex_buffers = NUMBER_OF_VERTEX_2D_BUFFERS,
              .vertex_buffer_descriptions = (SDL_GPUVertexBufferDescription[]){{
                  .slot = 0,
                  .pitch = sizeof(struct Vertex2D),
                  .input_rate = SDL_GPU_VERTEXINPUTRATE_VERTEX,
                  .instance_step_rate = 0,
              }},
              .num_vertex_attributes = NUMBER_OF_VERTEX_2D_ATTRIBUTES,
              .vertex_attributes = VERTEX_2D_ATTRIBUTES,
          },
      .primitive_type = SDL_GPU_PRIMITIVETYPE_TRIANGLELIST,
      .rasterizer_state =
          {
              .fill_mode = SDL_GPU_FILLMODE_FILL,
              .cull_mode = SDL_GPU_CULLMODE_FRONT, /* Important */
              .front_face = SDL_GPU_FRONTFACE_COUNTER_CLOCKWISE,
          },
      .target_info =
          {
              .num_color_targets = 1,
              .color_target_descriptions =
                  (SDL_GPUColorTargetDescription[]){
                      {
                          .format = SDL_GetGPUSwapchainTextureFormat(
                              context->device, context->window),
                          .blend_state = BLEND_STATE_2D,
                      },
                  },
          },
  };
  /* Create actual pipeline */
  SDL_GPUGraphicsPipeline *result =
      SDL_CreateGPUGraphicsPipeline(context->device, &pipeline_create_info);
  /* Done */
  return result;
}
