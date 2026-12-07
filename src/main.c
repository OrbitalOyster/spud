#define SDL_MAIN_USE_CALLBACKS 1

#include <SDL3/SDL_main.h>
#include <cglm/call.h>
#include <cglm/util.h>
#include <context.h>
#include <core/device.h>
#include <core/pipeline.h>
#include <core/sampler.h>
#include <core/shader.h>
#include <core/texture.h>
#include <stdlib.h>

SDL_AppResult SDL_AppInit(void **appstate, [[maybe_unused]] int argc,
                          [[maybe_unused]] char *argv[]) {
  SDL_Log("Initializing...");
  struct Context *context = calloc(1, sizeof(struct Context));
  context->my_var = 0.0f;
  *appstate = context;
  /* Window */
  context->window = SDL_CreateWindow("Spud", 640, 480, SDL_WINDOW_RESIZABLE);
  SDL_GetWindowSize(context->window, &context->window_width,
                    &context->window_height);
  if (context->window == nullptr) {
    SDL_Log("Unable to create window: %s", SDL_GetError());
    return SDL_APP_FAILURE;
  }
  /* GPU device */
  context->device = create_device();
  if (context->device == nullptr) {
    SDL_Log("Unable to create device: %s", SDL_GetError());
    return SDL_APP_FAILURE;
  }

  SDL_Log("GPU: %s", SDL_GetGPUDeviceDriver(context->device));
  if (!SDL_ClaimWindowForGPUDevice(context->device, context->window)) {
    SDL_Log("Unable to claim window for device: %s", SDL_GetError());
    return SDL_APP_FAILURE;
  }

  /* Enable/disable vsync */
  SDL_GPUPresentMode present_mode = SDL_GPU_PRESENTMODE_VSYNC;
  /* Uncapped fps */
  if (SDL_WindowSupportsGPUPresentMode(context->device, context->window,
                                       SDL_GPU_PRESENTMODE_IMMEDIATE))
    /* Uncapped fps */
    present_mode = SDL_GPU_PRESENTMODE_IMMEDIATE;
  else if (SDL_WindowSupportsGPUPresentMode(context->device, context->window,
                                            SDL_GPU_PRESENTMODE_MAILBOX))
    /* Uncapped fps without tearing (better) */
    present_mode = SDL_GPU_PRESENTMODE_MAILBOX;

  /* Set mode */
  if (!SDL_SetGPUSwapchainParameters(context->device, context->window,
                                     SDL_GPU_SWAPCHAINCOMPOSITION_SDR,
                                     present_mode))
    SDL_Log("Unable to set swapchain present mode: %s", SDL_GetError());

  /* Load shaders */
  SDL_GPUShader *vertex_shader =
      load_shader(context->device, "assets/shaders/bin/foo.vert", 0, 1);
  SDL_GPUShader *fragment_shader =
      load_shader(context->device, "assets/shaders/bin/foo.frag", 1, 1);
  if (vertex_shader == nullptr || fragment_shader == nullptr) {
    SDL_Log("Unable to load shaders");
    return SDL_APP_FAILURE;
  }
  /* Pipeline */
  context->pipeline = create_pipeline(context, vertex_shader, fragment_shader);
  if (context->pipeline == nullptr) {
    SDL_Log("Unable to create pipeline: %s", SDL_GetError());
    return SDL_APP_FAILURE;
  }
  /* Release shaders */
  SDL_ReleaseGPUShader(context->device, vertex_shader);
  SDL_ReleaseGPUShader(context->device, fragment_shader);
  /* Sampler */
  context->sampler = create_sampler(context->device);
  if (context->sampler == nullptr) {
    SDL_Log("Unable to create sampler: %s", SDL_GetError());
    return SDL_APP_FAILURE;
  }
  /* Texture */
  int w, h;
  context->crate =
      create_texture(context->device, "assets/textures/crate.png", &w, &h);
  if (context->crate == nullptr) {
    SDL_Log("Unable to create texture: %s", SDL_GetError());
    return SDL_APP_FAILURE;
  }
  SDL_Log("Crate: %d x %d", w, h);

  /* Actual mesh */
  constexpr Uint32 NUMBER_OF_VERTICES = 12;
  constexpr Uint32 NUMBER_OF_INDICES = 36;

  struct Vertex *vertices = calloc(NUMBER_OF_VERTICES, sizeof(struct Vertex));
  memcpy(vertices,
         (struct Vertex[]){
             /* Front side */
             {/* xyz */ -0.5f, 0.5f, 0.5f, /* uv */ 0.0f, 0.0f},
             {/* xyz */ 0.5f, 0.5f, 0.5f, /* uv */ 1.0f, 0.0f},
             {/* xyz */ 0.5f, -0.5f, 0.5f, /* uv */ 1.0f, 1.0f},
             {/* xyz */ -0.5f, -0.5f, 0.5f, /* uv */ 0.0f, 1.0f},
             /* Back side */
             {/* xyz */ -0.5f, 0.5f, -0.5f, /* uv */ 1.0f, 0.0f},
             {/* xyz */ 0.5f, 0.5f, -0.5f, /* uv */ 2.0f, 0.0f},
             {/* xyz */ 0.5f, -0.5f, -0.5f, /* uv */ 2.0f, 1.0f},
             {/* xyz */ -0.5f, -0.5f, -0.5f, /* uv */ 1.0f, 1.0f},
             /* Duplicates for proper textures */
             {/* xyz */ -0.5f, 0.5f, -0.5f, /* uv */ 0.0f, 1.0f}, /* 8 */
             {/* xyz */ 0.5f, 0.5f, -0.5f, /* uv */ 1.0f, 1.0f}, /* 9 */
             {/* xyz */ 0.5f, -0.5f, -0.5f, /* uv */ 1.0f, 0.0f}, /* 10 */
             {/* xyz */ -0.5f, -0.5f, -0.5f, /* uv */ 0.0f, 0.0f}, /* 11 */
         },
         NUMBER_OF_VERTICES * sizeof(struct Vertex));

  Uint32 *indices = calloc(NUMBER_OF_INDICES, sizeof(Uint32));
  memcpy(indices,
         (Uint32[]){
             0, 2, 1, 0, 3, 2, 1, 6, 5, 1, 2, 6, 5, 7, 4, 5, 6, 7,
             4, 3, 0, 4, 7, 3, 8, 1, 9, 8, 0, 1, 3, 10, 2, 3, 11, 10,
         },
         NUMBER_OF_INDICES * sizeof(Uint32));

  context->mesh = (struct Mesh){
      .number_of_vertices = NUMBER_OF_VERTICES,
      .vertices = vertices,
      .number_of_indices = NUMBER_OF_INDICES,
      .indices = indices,
  };

  glmc_mat4_identity(context->mesh.model);
  upload_mesh(context->device, &context->mesh);

  return SDL_APP_CONTINUE;
}

SDL_AppResult SDL_AppEvent(void *appstate, SDL_Event *event) {
  struct Context *context = (struct Context *)appstate;
  switch (event->type) {
    /* On exit request */
  case SDL_EVENT_QUIT:
    return SDL_APP_SUCCESS;
  case SDL_EVENT_WINDOW_RESIZED:
    context->window_width = event->window.data1;
    context->window_height = event->window.data2;
    SDL_Log("Window size set to %dx%d", context->window_width,
            context->window_height);
    break;
    /* On key down */
  case SDL_EVENT_KEY_DOWN:
    switch (event->key.key) {
    case SDLK_ESCAPE:
      return SDL_APP_SUCCESS;
    case SDLK_A:
      context->a_pressed = true;
      break;
    case SDLK_D:
      context->d_pressed = true;
      break;
    case SDLK_Q:
      context->q_pressed = true;
      break;
    case SDLK_E:
      context->e_pressed = true;
      break;
    }
    break;
    /* On key up */
  case SDL_EVENT_KEY_UP:
    switch (event->key.key) {
    case SDLK_A:
      context->a_pressed = false;
      break;
    case SDLK_D:
      context->d_pressed = false;
      break;
    case SDLK_Q:
      context->q_pressed = false;
      break;
    case SDLK_E:
      context->e_pressed = false;
      break;
    }
    break;
  }
  /* Nevermind */
  return SDL_APP_CONTINUE;
}

void tick(struct Context *context, Uint64 delta) {
  if (context->a_pressed)
    glmc_translate_x(context->mesh.model, -0.01f * (float)delta);
  if (context->d_pressed)
    glmc_translate_x(context->mesh.model, 0.01f * (float)delta);
  if (context->q_pressed)
    glmc_rotate(context->mesh.model, 0.01f * (float)delta,
                (vec3){0.0f, 1.0f, 0.0f});
  if (context->e_pressed)
    glmc_rotate(context->mesh.model, 0.01f * (float)delta,
                (vec3){1.0f, 0.0f, 0.0f});
}

SDL_AppResult SDL_AppIterate(void *appstate) {
  struct Context *context = (struct Context *)appstate;

  Uint64 ticks = SDL_GetTicks();
  tick(context, ticks - context->ticks);
  context->ticks = ticks;
  /* Command buffer */
  SDL_GPUCommandBuffer *command_buffer =
      SDL_AcquireGPUCommandBuffer(context->device);
  if (command_buffer == nullptr) {
    SDL_Log("Unable to acquire command buffer: %s", SDL_GetError());
    return SDL_APP_FAILURE;
  }
  /* Swapchain */
  SDL_GPUTexture *swapchain_texture;
  if (!SDL_WaitAndAcquireGPUSwapchainTexture(command_buffer, context->window,
                                             &swapchain_texture, nullptr,
                                             nullptr)) {
    SDL_Log("Unable to acquire swapchain texture: %s", SDL_GetError());
    return SDL_APP_FAILURE;
  }

  if (swapchain_texture != nullptr) {
    SDL_GPURenderPass *render_pass =
        SDL_BeginGPURenderPass(command_buffer,
                               &(SDL_GPUColorTargetInfo){
                                   .texture = swapchain_texture,
                                   .clear_color =
                                       {
                                           .r = 0.6f,
                                           .g = 0.7f,
                                           .b = 0.8f,
                                           .a = 1.0f,
                                       },
                                   .load_op = SDL_GPU_LOADOP_CLEAR,
                                   .store_op = SDL_GPU_STOREOP_STORE,
                               },
                               1, nullptr);

    SDL_BindGPUGraphicsPipeline(render_pass, context->pipeline);

    /* Vertices */
    SDL_BindGPUVertexBuffers(
        render_pass, 0,
        &(SDL_GPUBufferBinding){.buffer = context->mesh.vertex_buffer,
                                .offset = 0},
        1);
    /* Indices */
    SDL_BindGPUIndexBuffer(
        render_pass,
        &(SDL_GPUBufferBinding){.buffer = context->mesh.index_buffer,
                                .offset = 0},
        SDL_GPU_INDEXELEMENTSIZE_32BIT);
    /* Textures */
    SDL_BindGPUFragmentSamplers(
        render_pass, 0,
        &(SDL_GPUTextureSamplerBinding){.texture = context->crate,
                                        .sampler = context->sampler},
        1);

    /* Vertex uniforms */
    mat4 view;
    vec3 camera_position = {0.0f, 0.0f, 2.0f};
    vec3 camera_direction = {0.0f, 0.0f, -1.0f};
    vec3 camera_up = {0.0f, 1.0f, 0.0f};
    glmc_look(camera_position, camera_direction, camera_up, view);

    mat4 projection;
    glmc_mat4_identity(projection);
    glmc_perspective(glm_rad(75.0f),
                     (float)context->window_width /
                         (float)context->window_height,
                     0.1f, 100.0f, projection);

    mat4 mvp;
    glmc_mul(projection, view, view);
    glmc_mul(view, context->mesh.model, mvp);
    SDL_PushGPUVertexUniformData(command_buffer, 0, &mvp, sizeof(mvp));

    /* Fragment uniforms */
    // vec4 tint = {0.5f, 1.0f, 0.5f, 1.0f};
    vec4 tint = {1.0f, 1.0f, 1.0f, 1.0f};
    SDL_PushGPUFragmentUniformData(command_buffer, 0, &tint, sizeof(tint));

    /* Draw call */
    SDL_DrawGPUIndexedPrimitives(render_pass, context->mesh.number_of_indices,
                                 1, 0, 0, 0);
    /* Done */
    SDL_EndGPURenderPass(render_pass);
    SDL_SubmitGPUCommandBuffer(command_buffer);
  }

  return SDL_APP_CONTINUE;
}

void SDL_AppQuit(void *appstate, SDL_AppResult result) {
  switch (result) {
  case SDL_APP_CONTINUE: /* Should not happen */
    SDL_Log("Wut?!");
    break;
  case SDL_APP_SUCCESS:
    SDL_Log("Closing gracefully");
    break;
  case SDL_APP_FAILURE:
    SDL_Log("Crashed :(");
    break;
  }
  struct Context *context = (struct Context *)appstate;

  free_mesh(context->device, &context->mesh);

  SDL_ReleaseGPUSampler(context->device, context->sampler);
  SDL_ReleaseGPUTexture(context->device, context->crate);
  SDL_ReleaseGPUGraphicsPipeline(context->device, context->pipeline);

  SDL_ReleaseWindowFromGPUDevice(context->device, context->window);
  SDL_DestroyGPUDevice(context->device);
  SDL_DestroyWindow(context->window);
  free(context);
  SDL_Log("Bye\n");
}
