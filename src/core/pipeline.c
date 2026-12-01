#include <core/pipeline.h>
#include <core/shader.h>

#define NUMBER_OF_VERTEX_BUFFERS 1
#define NUMBER_OF_VERTEX_ATTRIBUTES 3

SDL_GPUGraphicsPipeline *create_pipeline(struct Context *context) {
  /* Load shaders */
  SDL_GPUShader *vertex_shader =
      load_shader(context, "assets/shaders/bin/foo.vert");
  SDL_GPUShader *fragment_shader =
      load_shader(context, "assets/shaders/bin/foo.frag");
  if (vertex_shader == nullptr || fragment_shader == nullptr) {
    SDL_Log("Unable to load shaders");
    return nullptr;
  }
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
              .vertex_attributes =
                  (SDL_GPUVertexAttribute[]){
                      {
                          .location = 0,
                          .buffer_slot = 0,
                          .format = SDL_GPU_VERTEXELEMENTFORMAT_FLOAT3,
                          .offset = 0 * sizeof(float),
                      },
                      {
                          .location = 1,
                          .buffer_slot = 0,
                          .format = SDL_GPU_VERTEXELEMENTFORMAT_FLOAT,
                          .offset = 1 * sizeof(float),
                      },
                      {
                          .location = 2,
                          .buffer_slot = 0,
                          .format = SDL_GPU_VERTEXELEMENTFORMAT_FLOAT,
                          .offset = 2 * sizeof(float),
                      },
                  },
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
              .color_target_descriptions =
                  (SDL_GPUColorTargetDescription[1]){
                      {.format = SDL_GetGPUSwapchainTextureFormat(
                           context->device, context->window)}},
              .num_color_targets = 1,
          },
  };
  /* Create actual pipeline */
  SDL_GPUGraphicsPipeline *result =
      SDL_CreateGPUGraphicsPipeline(context->device, &pipeline_create_info);
  if (result == nullptr) {
    SDL_Log("Unable to create pipeline: %s", SDL_GetError());
    return nullptr;
  }
  /* Release shaders */
  SDL_ReleaseGPUShader(context->device, vertex_shader);
  SDL_ReleaseGPUShader(context->device, fragment_shader);
  /* Done */
  return result;
}
