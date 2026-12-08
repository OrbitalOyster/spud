#include <core/pipeline.h>

#define NUMBER_OF_VERTEX_BUFFERS 1
#define NUMBER_OF_VERTEX_ATTRIBUTES 3

/* Vertex attributes */
const SDL_GPUVertexAttribute VERTEX_ATTRIBUTES[NUMBER_OF_VERTEX_ATTRIBUTES] = {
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

/* Blending */
const SDL_GPUColorTargetBlendState BLEND_STATE = {
    .enable_blend = true,
    .color_blend_op = SDL_GPU_BLENDOP_ADD,
    .alpha_blend_op = SDL_GPU_BLENDOP_ADD,
    .src_color_blendfactor = SDL_GPU_BLENDFACTOR_SRC_ALPHA,
    .dst_color_blendfactor = SDL_GPU_BLENDFACTOR_ONE_MINUS_SRC_ALPHA,
    .src_alpha_blendfactor = SDL_GPU_BLENDFACTOR_SRC_ALPHA,
    .dst_alpha_blendfactor = SDL_GPU_BLENDFACTOR_ONE_MINUS_SRC_ALPHA,
};

SDL_GPUGraphicsPipeline *create_pipeline(struct Context *context,
                                         SDL_GPUShader *vertex_shader,
                                         SDL_GPUShader *fragment_shader) {
  /* Pipeline parameters */
  SDL_GPUGraphicsPipelineCreateInfo pipeline_create_info = {
      .vertex_shader = vertex_shader,
      .fragment_shader = fragment_shader,
      .vertex_input_state =
          {
              .num_vertex_buffers = NUMBER_OF_VERTEX_BUFFERS,
              .vertex_buffer_descriptions = (SDL_GPUVertexBufferDescription[]){{
                  .slot = 0,
                  .pitch = sizeof(struct Vertex),
                  .input_rate = SDL_GPU_VERTEXINPUTRATE_VERTEX,
                  .instance_step_rate = 0,
              }},
              .num_vertex_attributes = NUMBER_OF_VERTEX_ATTRIBUTES,
              .vertex_attributes = VERTEX_ATTRIBUTES,
          },
      .primitive_type = SDL_GPU_PRIMITIVETYPE_TRIANGLELIST,
      .rasterizer_state =
          {
              .fill_mode = SDL_GPU_FILLMODE_FILL,
              .cull_mode = SDL_GPU_CULLMODE_BACK,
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
                          .blend_state = BLEND_STATE,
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
