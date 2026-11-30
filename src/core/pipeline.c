#include <core/pipeline.h>
#include <core/shader.h>

bool create_pipeline(struct Context *context) {
  /* Load shaders */
  SDL_GPUShader *vertex_shader =
      load_shader(context, "assets/shaders/bin/foo.vert");
  SDL_GPUShader *fragment_shader =
      load_shader(context, "assets/shaders/bin/foo.frag");
  if (vertex_shader == nullptr || fragment_shader == nullptr) {
    SDL_Log("Unable to load shaders");
    return false;
  }
  /* Buffer parameters */
  SDL_GPUVertexBufferDescription vertex_buffer_descriptions[1] = {{
      .slot = 0,
      .pitch = sizeof(struct Vertex),
      .input_rate = SDL_GPU_VERTEXINPUTRATE_VERTEX,
      .instance_step_rate = 0,
  }};
  /* Vertices are made out of 3 floats */
  SDL_GPUVertexAttribute vertex_attributes[3] = {
      {
          .location = 0,
          .buffer_slot = 0,
          .format = SDL_GPU_VERTEXELEMENTFORMAT_FLOAT,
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
  };
  /* Color data */
  SDL_GPUColorTargetDescription color_target_descriptions[1] = {
      {.format =
           SDL_GetGPUSwapchainTextureFormat(context->device, context->window)}};
  /* Pipeline parameters */
  SDL_GPUGraphicsPipelineCreateInfo pipeline_create_info = {
      .vertex_shader = vertex_shader,
      .fragment_shader = fragment_shader,
      .vertex_input_state =
          {
              .vertex_buffer_descriptions = vertex_buffer_descriptions,
              .num_vertex_buffers = 1,
              .vertex_attributes = vertex_attributes,
              .num_vertex_attributes = 3,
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
              .color_target_descriptions = color_target_descriptions,
              .num_color_targets = 1,
          },
  };
  /* Create actual pipeline */
  context->pipeline =
      SDL_CreateGPUGraphicsPipeline(context->device, &pipeline_create_info);
  if (context->pipeline == nullptr) {
    SDL_Log("Unable to create pipeline: %s", SDL_GetError());
    return false;
  }
  /* Release shaders */
  SDL_ReleaseGPUShader(context->device, vertex_shader);
  SDL_ReleaseGPUShader(context->device, fragment_shader);
  /* Done */
  return true;
}
