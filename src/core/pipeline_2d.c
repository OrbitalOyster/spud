#include <core/blending.h>
#include <core/pipeline_2d.h>
#include <geometry/vertex_2d.h>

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
              // .cull_mode = SDL_GPU_CULLMODE_FRONT, /* Important */
              .cull_mode = SDL_GPU_CULLMODE_NONE,
              .front_face = SDL_GPU_FRONTFACE_COUNTER_CLOCKWISE,
          },
      // .depth_stencil_state = /* TODO: Don't need this for 2D */
      // {
      //     .enable_depth_test = false,
      //     // .enable_depth_write = false,
      //     // .compare_op = SDL_GPU_COMPAREOP_LESS,
      // },
      .target_info =
          {
              .num_color_targets = 1,
              .has_depth_stencil_target = true,
              .depth_stencil_format = context->depth_format,
              .color_target_descriptions =
                  (SDL_GPUColorTargetDescription[]){
                      {
                          .format = SDL_GetGPUSwapchainTextureFormat(
                              context->device, context->window),
                          .blend_state = STANDART_BLEND_STATE,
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
