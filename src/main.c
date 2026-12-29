#include "cglm/call/affine.h"
#define SDL_MAIN_USE_CALLBACKS 1

#include <SDL3/SDL_main.h>
#include <SDL3_ttf/SDL_ttf.h>
#include <cglm/call.h>
#include <cglm/util.h>
#include <context.h>
#include <core/camera.h>
#include <core/device.h>
#include <core/pipeline.h>
#include <core/pipeline_2d.h>
#include <core/render_pass.h>
#include <core/sampler.h>
#include <core/shader.h>
#include <core/texture.h>
#include <core/transfer_buffer.h>
#include <geometry/test_crate.h>
#include <gui/font.h>
#include <gui/label.h>
#include <stdlib.h>

constexpr char lorem_ipsum[] =
    "Lorem ipsum dolor sit amet, consectetur adipiscing elit, sed do eiusmod "
    "tempor incididunt ut labore et dolore magna aliqua. \nUt enim ad minim "
    "veniam, quis nostrud exercitation ullamco laboris nisi ut aliquip ex ea "
    "commodo consequat. \nDuis aute irure dolor in reprehenderit in voluptate "
    "velit esse cillum dolore eu fugiat nulla pariatur. Excepteur sint "
    "occaecat cupidatat non proident, sunt in culpa qui officia deserunt "
    "mollit anim id est laborum.";

/* For future reference */
void compute_normal(vec3 v0, vec3 v1, vec3 v2, vec3 dest_normal) {
  vec3 edge1, edge2;
  glmc_vec3_sub(v1, v0, edge1);
  glmc_vec3_sub(v2, v0, edge2);
  glmc_vec3_crossn(edge1, edge2, dest_normal);
}

SDL_AppResult SDL_AppInit(void **appstate, [[maybe_unused]] int argc,
                          [[maybe_unused]] char *argv[]) {
  SDL_Log("Initializing...");
  struct Context *context = calloc(1, sizeof(struct Context));
  context->my_var = 64.0f;
  *appstate = context;
  /* Window */
  context->window = SDL_CreateWindow("Spud", 640, 480, SDL_WINDOW_RESIZABLE);
  SDL_GetWindowSizeInPixels(context->window, &context->window_width,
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

  /* Depth testing */
  context->depth_format = SDL_GPU_TEXTUREFORMAT_D32_FLOAT;
  if (!SDL_GPUTextureSupportsFormat(
          context->device, context->depth_format, SDL_GPU_TEXTURETYPE_2D,
          SDL_GPU_TEXTUREUSAGE_DEPTH_STENCIL_TARGET)) {
    context->depth_format = SDL_GPU_TEXTUREFORMAT_D24_UNORM;
    SDL_Log("Depth format unsupported");
  }

  context->depth_texture_create_info =
      calloc(1, sizeof(SDL_GPUTextureCreateInfo));
  *context->depth_texture_create_info = (SDL_GPUTextureCreateInfo){
      .type = SDL_GPU_TEXTURETYPE_2D,
      .format = context->depth_format,
      .usage = SDL_GPU_TEXTUREUSAGE_DEPTH_STENCIL_TARGET,
      .width = (Uint32)context->window_width,
      .height = (Uint32)context->window_height,
      .layer_count_or_depth = 1,
      .num_levels = 1,
      .sample_count = SDL_GPU_SAMPLECOUNT_1};

  context->depth_texture =
      SDL_CreateGPUTexture(context->device, context->depth_texture_create_info);

  /* Text engine */
  if (TTF_Init() == false) {
    SDL_Log("Unable to init ttf library: %s", SDL_GetError());
    return SDL_APP_FAILURE;
  }
  context->text_engine = TTF_CreateGPUTextEngine(context->device);
  if (context->text_engine == nullptr) {
    SDL_Log("Unable to create text engine: %s", SDL_GetError());
    return SDL_APP_FAILURE;
  }
  /* Fonts */
  context->font1 =
      create_font("assets/fonts/Lilex-Regular.ttf", 16.0f, TTF_STYLE_NORMAL);
  if (context->font1 == nullptr) {
    SDL_Log("Unable to create font: %s", SDL_GetError());
    return SDL_APP_FAILURE;
  }

  context->font2 = create_font("assets/fonts/Lunasima-Regular.ttf", 96.0f,
                               TTF_STYLE_UNDERLINE);
  if (context->font2 == nullptr) {
    SDL_Log("Unable to create font: %s", SDL_GetError());
    return SDL_APP_FAILURE;
  }

  /* Load shaders */
  SDL_GPUShader *vertex_shader =
      load_shader(context->device, "assets/shaders/bin/foo.vert", 0, 1);
  SDL_GPUShader *fragment_shader =
      load_shader(context->device, "assets/shaders/bin/foo.frag", 1, 1);
  if (vertex_shader == nullptr || fragment_shader == nullptr) {
    SDL_Log("Unable to load shaders");
    return SDL_APP_FAILURE;
  }

  SDL_GPUShader *vertex_2d_shader =
      load_shader(context->device, "assets/shaders/bin/2d.vert", 0, 1);
  SDL_GPUShader *fragment_2d_shader =
      load_shader(context->device, "assets/shaders/bin/2d.frag", 1, 1);
  if (vertex_2d_shader == nullptr || fragment_2d_shader == nullptr) {
    SDL_Log("Unable to load shaders");
    return SDL_APP_FAILURE;
  }

  SDL_GPUShader *vertex_sprite_shader =
      load_shader(context->device, "assets/shaders/bin/sprite.vert", 0, 1);
  SDL_GPUShader *fragment_sprite_shader =
      load_shader(context->device, "assets/shaders/bin/sprite.frag", 1, 0);
  if (vertex_sprite_shader == nullptr || fragment_sprite_shader == nullptr) {
    SDL_Log("Unable to load shaders");
    return SDL_APP_FAILURE;
  }

  SDL_GPUShader *vertex_text_shader =
      load_shader(context->device, "assets/shaders/bin/text.vert", 0, 1);
  SDL_GPUShader *fragment_text_shader =
      load_shader(context->device, "assets/shaders/bin/text.frag", 1, 0);
  if (vertex_text_shader == nullptr || fragment_text_shader == nullptr) {
    SDL_Log("Unable to load shaders");
    return SDL_APP_FAILURE;
  }

  /* Pipeline */
  context->pipeline = create_pipeline(context, vertex_shader, fragment_shader);
  if (context->pipeline == nullptr) {
    SDL_Log("Unable to create pipeline: %s", SDL_GetError());
    return SDL_APP_FAILURE;
  }

  /* 2D pipeline */
  context->pipeline_2d =
      create_pipeline_2d(context, vertex_2d_shader, fragment_2d_shader);
  if (context->pipeline_2d == nullptr) {
    SDL_Log("Unable to create 2d pipeline: %s", SDL_GetError());
    return SDL_APP_FAILURE;
  }

  context->pipeline_sprites =
      create_pipeline_2d(context, vertex_sprite_shader, fragment_sprite_shader);
  if (context->pipeline_sprites == nullptr) {
    SDL_Log("Unable to create sprite pipeline: %s", SDL_GetError());
    return SDL_APP_FAILURE;
  }

  /* Text pipeline */
  context->pipeline_text =
      create_pipeline_2d(context, vertex_text_shader, fragment_text_shader);
  if (context->pipeline_text == nullptr) {
    SDL_Log("Unable to create text pipeline: %s", SDL_GetError());
    return SDL_APP_FAILURE;
  }

  /* Release shaders */
  SDL_ReleaseGPUShader(context->device, vertex_shader);
  SDL_ReleaseGPUShader(context->device, fragment_shader);

  SDL_ReleaseGPUShader(context->device, vertex_text_shader);
  SDL_ReleaseGPUShader(context->device, fragment_text_shader);

  SDL_ReleaseGPUShader(context->device, vertex_2d_shader);
  SDL_ReleaseGPUShader(context->device, fragment_2d_shader);

  /* Sampler */
  context->sampler = create_sampler(context->device);
  if (context->sampler == nullptr) {
    SDL_Log("Unable to create sampler: %s", SDL_GetError());
    return SDL_APP_FAILURE;
  }

  /* Textures */
  int w, h;
  context->test_crate_texture =
      create_texture(context->device, "assets/textures/crate.png", &w, &h);
  if (context->test_crate_texture == nullptr) {
    SDL_Log("Unable to create texture: %s", SDL_GetError());
    return SDL_APP_FAILURE;
  }
  SDL_Log("Crate texture: %dx%d", w, h);
  context->goose_texture =
      create_texture(context->device, "assets/textures/goose.png", &w, &h);
  if (context->goose_texture == nullptr) {
    SDL_Log("Unable to create texture: %s", SDL_GetError());
    return SDL_APP_FAILURE;
  }
  SDL_Log("Goose texture: %dx%d", w, h);

  /* Transfer buffer */
  constexpr int MAX_TRANSFER_BUFFER_SIZE =
      1024 * 64 * 5; /* TODO: No magic numbers */
  context->transfer_buffer =
      create_transfer_buffer(context->device, MAX_TRANSFER_BUFFER_SIZE);

  /* Meshes */
  context->test_crate_mesh1 = create_test_crate_mesh(context->device);
  if (upload_mesh(context->device, context->test_crate_mesh1,
                  context->transfer_buffer) == false) {
    SDL_Log("Unable to upload mesh: %s", SDL_GetError());
    return SDL_APP_FAILURE;
  }
  context->test_crate_mesh2 = create_test_crate_mesh(context->device);
  if (upload_mesh(context->device, context->test_crate_mesh2,
                  context->transfer_buffer) == false) {
    SDL_Log("Unable to upload mesh: %s", SDL_GetError());
    return SDL_APP_FAILURE;
  }
  glmc_translate_x(context->test_crate_mesh2->model, 1.0f);

  struct Vertex2D vertices_2d[4] = {
      {100.0f, 300.0f, 0.0f, 0.0f, 100, 0, 255, 255}, /* Top-left */
      {600.0f, 300.0f, 1.0f, 0.0f, 255, 0, 255, 255}, /* Top-right */
      {600.0f, 500.0f, 1.0f, 1.0f, 255, 0, 255, 255}, /* Bottom-right */
      {100.0f, 500.0f, 0.0f, 1.0f, 255, 0, 255, 255}, /* Bottom-left */
  };

  Uint32 indices_2d[6] = {0, 1, 2, 0, 2, 3};
  context->test_2d_mesh = create_mesh(context->device, 4, vertices_2d,
                                      sizeof(struct Vertex2D), 6, indices_2d);
  if (upload_mesh(context->device, context->test_2d_mesh,
                  context->transfer_buffer) == false) {
    SDL_Log("Unable to upload mesh: %s", SDL_GetError());
    return SDL_APP_FAILURE;
  }

  context->goose = create_sprite(context->device, context->transfer_buffer,
                                 context->goose_texture);
  if (context->goose == nullptr) {
    SDL_Log("Unable to create sprite: %s", SDL_GetError());
    return SDL_APP_FAILURE;
  }

  context->fps_label =
      create_label(context->text_engine, context->font1,
                   (SDL_Color){205, 214, 214, 255}, lorem_ipsum);
  update_label_geometry(context->device, context->transfer_buffer,
                        context->fps_label);

  /* Default camera */
  context->camera = create_camera();
  context->camera->position[2] = 2.0f;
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
    case SDLK_F:
      vec3 center = {0.0f, 0.0f, 0.0f};
      camera_look_at(context->camera, center);
      break;
    case SDLK_T:
      context->my_var -= 2;
      TTF_SetTextFont(context->fps_label->ttf_text, context->font2->ttf_font);
      update_label_geometry(context->device, context->transfer_buffer,
                            context->fps_label);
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
    context->camera->position[0] -= 0.01f * (float)delta;
  if (context->d_pressed)
    context->camera->position[0] += 0.01f * (float)delta;
  if (context->q_pressed)
    glmc_rotate(context->test_crate_mesh1->model, 0.005f * (float)delta,
                (vec3){0.0f, 1.0f, 0.0f});
  if (context->e_pressed)
    glmc_rotate(context->test_crate_mesh1->model, 0.005f * (float)delta,
                (vec3){1.0f, 0.0f, 0.0f});
}

/* TODO: Not here */
struct FragmentUniforms {
  vec3 tint;
  // float _pad0;
  vec3 camera_position;
  // float _pad1;
};

struct VertexUniform {
  mat4 model;
  mat4 vp;
};

struct GUIFragUniform {
  float border_width;
  Uint32 border_color;
  float corner_radius;
};

Uint32 color_to_uint32(SDL_Color color) {
  return ((Uint32)color.a << 24) | ((Uint32)color.b << 16) |
         ((Uint32)color.g << 8) | ((Uint32)color.r);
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
  Uint32 swapchain_texture_width, swapchain_texture_height;
  if (!SDL_WaitAndAcquireGPUSwapchainTexture(
          command_buffer, context->window, &swapchain_texture,
          &swapchain_texture_width, &swapchain_texture_height)) {
    SDL_Log("Unable to acquire swapchain texture: %s", SDL_GetError());
    return SDL_APP_FAILURE;
  }

  if (context->depth_texture_create_info->width != swapchain_texture_width ||
      context->depth_texture_create_info->height != swapchain_texture_height) {
    SDL_ReleaseGPUTexture(context->device, context->depth_texture);
    context->depth_texture_create_info->width = swapchain_texture_width;
    context->depth_texture_create_info->height = swapchain_texture_height;
    context->depth_texture = SDL_CreateGPUTexture(
        context->device, context->depth_texture_create_info);
    SDL_Log("Resized swapchain to %dx%d", swapchain_texture_width,
            swapchain_texture_height);
  }

  if (swapchain_texture != nullptr) {

    SDL_GPURenderPass *render_pass =
        create_render_pass(context, swapchain_texture, command_buffer);

    /* 3D */
    SDL_BindGPUGraphicsPipeline(render_pass, context->pipeline);

    /* Vertices */
    SDL_BindGPUVertexBuffers(
        render_pass, 0,
        &(SDL_GPUBufferBinding){
            .buffer = context->test_crate_mesh2->vertex_buffer, .offset = 0},
        1);
    /* Indices */
    SDL_BindGPUIndexBuffer(
        render_pass,
        &(SDL_GPUBufferBinding){
            .buffer = context->test_crate_mesh2->index_buffer, .offset = 0},
        SDL_GPU_INDEXELEMENTSIZE_32BIT);
    /* Textures */
    SDL_BindGPUFragmentSamplers(
        render_pass, 0,
        &(SDL_GPUTextureSamplerBinding){.texture = context->test_crate_texture,
                                        .sampler = context->sampler},
        1);
    /* Vertex uniforms */
    struct VertexUniform vu2;
    glmc_mat4_copy(context->test_crate_mesh2->model, vu2.model);
    get_vp(context->camera,
           (float)context->window_width / (float)context->window_height,
           &vu2.vp);
    SDL_PushGPUVertexUniformData(command_buffer, 0, &vu2,
                                 sizeof(struct VertexUniform));
    /* Fragment uniforms */
    SDL_PushGPUFragmentUniformData(
        command_buffer, 0,
        &(struct FragmentUniforms){
            .tint = {0.5f, 1.0f, 0.5f},
            .camera_position = {*context->camera->position},
        },
        sizeof(struct FragmentUniforms));
    /* Draw call */
    SDL_DrawGPUIndexedPrimitives(
        render_pass, context->test_crate_mesh2->number_of_indices, 1, 0, 0, 0);

    /* Vertices */
    SDL_BindGPUVertexBuffers(
        render_pass, 0,
        &(SDL_GPUBufferBinding){
            .buffer = context->test_crate_mesh1->vertex_buffer, .offset = 0},
        1);
    /* Indices */
    SDL_BindGPUIndexBuffer(
        render_pass,
        &(SDL_GPUBufferBinding){
            .buffer = context->test_crate_mesh1->index_buffer, .offset = 0},
        SDL_GPU_INDEXELEMENTSIZE_32BIT);
    /* Textures */
    SDL_BindGPUFragmentSamplers(
        render_pass, 0,
        &(SDL_GPUTextureSamplerBinding){.texture = context->test_crate_texture,
                                        .sampler = context->sampler},
        1);
    /* Vertex uniforms */
    struct VertexUniform vu;
    glmc_mat4_copy(context->test_crate_mesh1->model, vu.model);
    get_vp(context->camera,
           (float)context->window_width / (float)context->window_height,
           &vu.vp);
    SDL_PushGPUVertexUniformData(command_buffer, 0, &vu,
                                 sizeof(struct VertexUniform));
    /* Fragment uniforms */
    SDL_PushGPUFragmentUniformData(
        command_buffer, 0,
        &(struct FragmentUniforms){
            .tint = {1.0f, 1.0f, 1.0f},
            .camera_position = {*context->camera->position},
        },
        sizeof(struct FragmentUniforms));
    /* Draw call */
    SDL_DrawGPUIndexedPrimitives(
        render_pass, context->test_crate_mesh1->number_of_indices, 1, 0, 0, 0);

    SDL_BindGPUGraphicsPipeline(render_pass, context->pipeline_text);
    /* Labels */
    render_label(context->fps_label, render_pass, context->sampler,
                 command_buffer, (float)swapchain_texture_width,
                 (float)swapchain_texture_height, 10.f, 32.0f);

    /* 2D */
    SDL_BindGPUGraphicsPipeline(render_pass, context->pipeline_2d);

    /* Vertices */
    SDL_BindGPUVertexBuffers(
        render_pass, 0,
        &(SDL_GPUBufferBinding){.buffer = context->test_2d_mesh->vertex_buffer,
                                .offset = 0},
        1);
    /* Indices */
    SDL_BindGPUIndexBuffer(
        render_pass,
        &(SDL_GPUBufferBinding){.buffer = context->test_2d_mesh->index_buffer,
                                .offset = 0},
        SDL_GPU_INDEXELEMENTSIZE_32BIT);
    /* Textures */
    SDL_BindGPUFragmentSamplers(
        render_pass, 0,
        &(SDL_GPUTextureSamplerBinding){.texture = context->test_crate_texture,
                                        .sampler = context->sampler},
        1);
    /* Vertex uniforms */
    mat4 ortho0;
    glmc_ortho(0.0f, (float)swapchain_texture_width,
               (float)swapchain_texture_height, 0.0f, 0.0f, 1.0f, ortho0);
    SDL_PushGPUVertexUniformData(command_buffer, 0, &ortho0, sizeof(ortho0));
    /* Fragment uniforms */
    struct GUIFragUniform gui_frag_uniform = {
        .border_color = color_to_uint32((SDL_Color){100, 100, 200, 255}),
        .border_width = 2.0f,
        .corner_radius = 6.0f,
    };
    SDL_PushGPUFragmentUniformData(command_buffer, 0, &gui_frag_uniform,
                                   sizeof(struct GUIFragUniform));
    /* Draw call */
    SDL_DrawGPUIndexedPrimitives(
        render_pass, context->test_2d_mesh->number_of_indices, 1, 0, 0, 0);

    /* Sprites */
    // render_sprite(context->goose, render_pass, context->sampler, command_buffer,
    //               (float)swapchain_texture_width,
    //               (float)swapchain_texture_height, 200, 200);

    /* Sprites */
    SDL_BindGPUGraphicsPipeline(render_pass, context->pipeline_sprites);

    /* Vertices */
    SDL_BindGPUVertexBuffers(
        render_pass, 0,
        &(SDL_GPUBufferBinding){.buffer = context->goose->vertex_buffer,
                                .offset = 0},
        1);
    /* Indices */
    SDL_BindGPUIndexBuffer(
        render_pass,
        &(SDL_GPUBufferBinding){.buffer = context->goose->index_buffer,
                                .offset = 0},
        SDL_GPU_INDEXELEMENTSIZE_32BIT);
    /* Textures */
    SDL_BindGPUFragmentSamplers(
        render_pass, 0,
        &(SDL_GPUTextureSamplerBinding){.texture = context->goose_texture,
                                        .sampler = context->sampler},
        1);
    /* Vertex uniforms */
    mat4 ortho1;
    glmc_ortho(0.0f, (float)swapchain_texture_width,
               (float)swapchain_texture_height, 0.0f, 0.0f, 1.0f, ortho1);
    glmc_translate_x(ortho1, 100.0f);
    glmc_translate_y(ortho1, -60.0f);
    SDL_PushGPUVertexUniformData(command_buffer, 0, &ortho1, sizeof(ortho1));

    /* Draw call */
    SDL_DrawGPUIndexedPrimitives(render_pass, 6, 1, 0, 0, 0);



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

  free_mesh(context->device, context->test_crate_mesh1);
  free_mesh(context->device, context->test_crate_mesh2);
  free_mesh(context->device, context->test_2d_mesh);
  free_label(context->device, context->fps_label);
  free_font(context->font1);
  free_font(context->font2);

  TTF_DestroyGPUTextEngine(context->text_engine);
  TTF_Quit();

  SDL_ReleaseGPUSampler(context->device, context->sampler);
  SDL_ReleaseGPUTexture(context->device, context->depth_texture);
  SDL_ReleaseGPUTexture(context->device, context->test_crate_texture);
  SDL_ReleaseGPUGraphicsPipeline(context->device, context->pipeline_2d);
  SDL_ReleaseGPUGraphicsPipeline(context->device, context->pipeline_text);
  SDL_ReleaseGPUGraphicsPipeline(context->device, context->pipeline);

  SDL_ReleaseWindowFromGPUDevice(context->device, context->window);
  free_transfer_buffer(context->device, context->transfer_buffer);
  SDL_DestroyGPUDevice(context->device);
  SDL_DestroyWindow(context->window);
  free(context);

  SDL_Log("Bye\n");
}
