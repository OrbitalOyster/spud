#include "SDL3/SDL_log.h"
#include "core/text.h"
#include <stdio.h>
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
#include <core/test_crate.h>
#include <core/texture.h>
#include <core/transfer_buffer.h>
#include <stdlib.h>

constexpr char lorem_ipsum[] =
    "Lorem ipsum dolor sit amet, consectetur adipiscing elit, sed do eiusmod "
    "tempor incididunt ut labore et dolore magna aliqua. Ut enim ad minim "
    "veniam, quis nostrud exercitation ullamco laboris nisi ut aliquip ex ea "
    "commodo consequat. Duis aute irure dolor in reprehenderit in voluptate "
    "velit esse cillum dolore eu fugiat nulla pariatur. Excepteur sint "
    "occaecat cupidatat non proident, sunt in culpa qui officia deserunt "
    "mollit anim id est laborum.";

// struct Mesh2D *text_meshes[2];
// SDL_GPUTexture *font_textures[2];

struct Text *my_text;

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
  context->my_var = 0.0f;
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
  /* Font */
  context->font = TTF_OpenFont("assets/fonts/Lunasima-Regular.ttf", 36.0f);
  if (context->font == nullptr) {
    SDL_Log("Unable to load font: %s", SDL_GetError());
    return SDL_APP_FAILURE;
  }
  TTF_SetFontStyle(context->font, TTF_STYLE_UNDERLINE);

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
      load_shader(context->device, "assets/shaders/bin/2d.frag", 1, 0);
  if (vertex_2d_shader == nullptr || fragment_2d_shader == nullptr) {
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
    SDL_Log("Unable to create text pipeline: %s", SDL_GetError());
    return SDL_APP_FAILURE;
  }

  /* Release shaders */
  SDL_ReleaseGPUShader(context->device, vertex_shader);
  SDL_ReleaseGPUShader(context->device, fragment_shader);

  SDL_ReleaseGPUShader(context->device, vertex_2d_shader);
  SDL_ReleaseGPUShader(context->device, fragment_2d_shader);

  /* Sampler */
  context->sampler = create_sampler(context->device);
  if (context->sampler == nullptr) {
    SDL_Log("Unable to create sampler: %s", SDL_GetError());
    return SDL_APP_FAILURE;
  }
  /* Texture */
  int w, h;
  context->test_crate_texture =
      create_texture(context->device, "assets/textures/crate.png", &w, &h);
  if (context->test_crate_texture == nullptr) {
    SDL_Log("Unable to create texture: %s", SDL_GetError());
    return SDL_APP_FAILURE;
  }
  SDL_Log("Crate texture: %d x %d", w, h);

  /* Transfer buffer */
  constexpr int MAX_TRANSFER_BUFFER_SIZE =
      1024 * 64 * 5; /* TODO: No magic numbers */
  SDL_GPUTransferBuffer *transfer_buffer =
      create_transfer_buffer(context->device, MAX_TRANSFER_BUFFER_SIZE);

  /* Meshes */
  context->test_crate_mesh1 = create_test_crate_mesh(context->device);
  if (upload_mesh(context->device, context->test_crate_mesh1,
                  transfer_buffer) == false) {
    SDL_Log("Unable to upload mesh: %s", SDL_GetError());
    return SDL_APP_FAILURE;
  }
  context->test_crate_mesh2 = create_test_crate_mesh(context->device);
  if (upload_mesh(context->device, context->test_crate_mesh2,
                  transfer_buffer) == false) {
    SDL_Log("Unable to upload mesh: %s", SDL_GetError());
    return SDL_APP_FAILURE;
  }
  glmc_translate_x(context->test_crate_mesh2->model, 1.0f);

  struct Vertex2D vertices_2d[4] = {
      {100.0f, 100.0f, 0.0f, 0.0f}, // Top-left
      {200.0f, 100.0f, 1.0f, 0.0f}, // Top-right
      {200.0f, 200.0f, 1.0f, 1.0f}, // Bottom-right
      {100.0f, 200.0f, 0.0f, 1.0f}, // Bottom-left

      // {1.0f, 4.0f, 0.009766f, 0.0f},
      // {9.0f, 4.0f, 0.017578f, 0.0f},
      // {9.0f, 15.0f, 0.017578f, 0.010742f},
      // {1.0f, 15.0f, 0.009766f, 0.010742f},
  };

  Uint32 indices_2d[6] = {0, 1, 2, 0, 2, 3};
  context->test_2d_mesh =
      create_mesh_2d(context->device, 4, vertices_2d, 6, indices_2d);
  if (upload_mesh_2d(context->device, context->test_2d_mesh, transfer_buffer) ==
      false) {
    SDL_Log("Unable to upload mesh: %s", SDL_GetError());
    return SDL_APP_FAILURE;
  }

  my_text = create_text(context->device, transfer_buffer, context->text_engine, context->font, lorem_ipsum);

  // context->fps_label =
  //     TTF_CreateText(context->text_engine, context->font, lorem_ipsum, 0);
  // if (!context->fps_label) {
  //   SDL_Log("Unable to create label: %s", SDL_GetError());
  //   return SDL_APP_FAILURE;
  // }

  // TTF_GPUAtlasDrawSequence *seq = TTF_GetGPUTextDrawData(context->fps_label);
  // /* Count vertices and indices */
  // // Uint32 total_vertices = 0;
  // // Uint32 total_indices = 0;
  // // for (TTF_GPUAtlasDrawSequence *s = seq; s != nullptr; s = s->next) {
  // //   total_vertices += (Uint32)s->num_vertices;
  // //   total_indices += (Uint32)s->num_indices;
  // // }

  // int n = 0;
  // for (TTF_GPUAtlasDrawSequence *s = seq; s != nullptr; s = s->next) {
  //   struct Vertex2D *text_mesh_vertices =
  //       calloc((size_t)s->num_vertices, sizeof(struct Vertex2D));
  //   Uint32 *text_mesh_indices = calloc((size_t)s->num_indices, sizeof(Uint32));

  //   font_textures[n] = s->atlas_texture;

  //   for (int i = 0; i < s->num_vertices; i++) {
  //     text_mesh_vertices[i] = (struct Vertex2D){
  //         .x = s->xy[i].x,
  //         .y = -s->xy[i].y,
  //         .u = s->uv[i].x,
  //         .v = s->uv[i].y,
  //     };

  //     if (s->atlas_texture == NULL) {
  //       text_mesh_vertices[i].u = -1.0f;
  //       text_mesh_vertices[i].v = -1.0f;
  //     }
  //   }
  //   memcpy(text_mesh_indices, s->indices,
  //          (size_t)s->num_indices * sizeof(Uint32));
  //   text_meshes[n] = create_mesh_2d(context->device, (Uint32)s->num_vertices,
  //                                   text_mesh_vertices, (Uint32)s->num_indices,
  //                                   text_mesh_indices);

  //   // free(text_mesh_vertices);
  //   // free(text_mesh_indices);

  //   if (upload_mesh_2d(context->device, text_meshes[n], transfer_buffer) ==
  //       false) {
  //     SDL_Log("Unable to upload mesh: %s", SDL_GetError());
  //     return SDL_APP_FAILURE;
  //   }

  //   n++;
  //   SDL_Log("vertices: %d; indices: %d; n: %d", s->num_vertices, s->num_indices,
  //           n);
  // }

  free_transfer_buffer(context->device, transfer_buffer);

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
  float _pad0;
  vec3 camera_position;
  float _pad1;
};

struct VertexUniform {
  mat4 model;
  mat4 vp;
};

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

    /* 2D */
    SDL_BindGPUGraphicsPipeline(render_pass, context->pipeline_2d);

    for (int n = 0; n < 2; n++) {
      /* Vertices */
      SDL_BindGPUVertexBuffers(
          render_pass, 0,
          &(SDL_GPUBufferBinding){
              // .buffer = context->test_2d_mesh->vertex_buffer,
              .buffer = my_text->meshes[n]->vertex_buffer,
              .offset = 0},
          1);
      /* Indices */
      SDL_BindGPUIndexBuffer(
          render_pass,
          &(SDL_GPUBufferBinding){
              // .buffer = context->test_2d_mesh->index_buffer,
              .buffer = my_text->meshes[n]->index_buffer,
              .offset = 0},
          SDL_GPU_INDEXELEMENTSIZE_32BIT);
      /* Textures */
      if (my_text->textures[n] != NULL)
        SDL_BindGPUFragmentSamplers(
            render_pass, 0,
            &(SDL_GPUTextureSamplerBinding){
                // .texture = context->test_crate_texture,
                .texture = my_text->textures[n],
                .sampler = context->sampler},
            1);
      /* Vertex uniforms */
      mat4 ortho;
      glmc_ortho(0.0f, (float)context->window_width,
                 (float)context->window_height, 0.0f, 0.0f, 1.0f, ortho);
      // glmc_translate_x(ortho, (float)context->window_width / 2.0f);
      // glmc_translate_y(ortho, (float)context->window_height / 2.0f);
      glmc_translate_x(ortho, 10.0f);
      glmc_translate_y(ortho, 10.0f);
      SDL_PushGPUVertexUniformData(command_buffer, 0, &ortho, sizeof(ortho));
      /* Draw call */
      SDL_DrawGPUIndexedPrimitives(
          // render_pass, context->test_2d_mesh->number_of_indices, 1, 0, 0, 0);
          render_pass, my_text->meshes[n]->number_of_indices, 1, 0, 0, 0);
    }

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

  TTF_DestroyText(my_text->ttf_text);
  TTF_DestroyGPUTextEngine(context->text_engine);
  TTF_CloseFont(context->font);
  TTF_Quit();

  free_mesh(context->device, context->test_crate_mesh1);
  free_mesh(context->device, context->test_crate_mesh2);
  free_mesh_2d(context->device, context->test_2d_mesh);
  free_mesh_2d(context->device, my_text->meshes[0]);
  free_mesh_2d(context->device, my_text->meshes[1]);

  SDL_ReleaseGPUSampler(context->device, context->sampler);
  SDL_ReleaseGPUTexture(context->device, context->depth_texture);
  SDL_ReleaseGPUTexture(context->device, context->test_crate_texture);
  SDL_ReleaseGPUGraphicsPipeline(context->device, context->pipeline_2d);
  SDL_ReleaseGPUGraphicsPipeline(context->device, context->pipeline);

  SDL_ReleaseWindowFromGPUDevice(context->device, context->window);
  SDL_DestroyGPUDevice(context->device);
  SDL_DestroyWindow(context->window);
  free(context);

  SDL_Log("Bye\n");
}
