#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

#define SDL_MAIN_USE_CALLBACKS 1
#include <SDL3/SDL_main.h>

#include "context.h"

#define MAX_FILENAME 4096

struct SDL_FColor bg_color = {
    .r = 0.6f,
    .g = 0.7f,
    .b = 0.8f,
    .a = 1.0f,
};

struct Vertex {
  float x, y, z;
};

SDL_GPUShader *load_shader(struct Context *context, char *filename) {
  SDL_Log("Loading shader: %s", filename);
  /* Deduce shader stage (vertex or fragment) from filename */
  SDL_GPUShaderStage stage;
  if (strstr(filename, ".vert") != nullptr) {
    stage = SDL_GPU_SHADERSTAGE_VERTEX;
  } else if (strstr(filename, ".frag") != nullptr) {
    stage = SDL_GPU_SHADERSTAGE_FRAGMENT;
  } else {
    SDL_Log("Invalid shader filename: %s", filename);
    return nullptr;
  }
  /* Deduce format, entrypoint, file extension */
  SDL_GPUShaderFormat format = SDL_GPU_SHADERFORMAT_INVALID;
  char *entrypoint;
  char *extension;
  SDL_GPUShaderFormat backendFormats = SDL_GetGPUShaderFormats(context->device);
  if (backendFormats & SDL_GPU_SHADERFORMAT_SPIRV) {
    format = SDL_GPU_SHADERFORMAT_SPIRV;
    extension = ".spv";
    SDL_Log("SPIRV supported");
    entrypoint = "main";
  } else if (backendFormats & SDL_GPU_SHADERFORMAT_MSL) {
    format = SDL_GPU_SHADERFORMAT_MSL;
    extension = ".msl";
    SDL_Log("MSL supported");
    entrypoint = "main0";
  } else if (backendFormats & SDL_GPU_SHADERFORMAT_DXIL) {
    format = SDL_GPU_SHADERFORMAT_DXIL;
    extension = ".dxil";
    SDL_Log("DXIL supported");
    entrypoint = "main";
  } else {
    SDL_Log("No shaders for %s", SDL_GetGPUDeviceDriver(context->device));
    return nullptr;
  }
  /* Load shader code */
  char full_filename[MAX_FILENAME];
  /* TODO: Proper filesystem handling */
  snprintf(full_filename, sizeof(full_filename), "%sassets/shaders/bin/%s%s",
           context->directory, filename, extension);
  SDL_Log("Loading %s", full_filename);
  size_t file_size;
  void *code = SDL_LoadFile(full_filename, &file_size);
  if (code == nullptr) {
    SDL_Log("Unable to load shader from file: %s", SDL_GetError());
    return nullptr;
  }
  /* Create actual shader */
  SDL_GPUShaderCreateInfo info = {
      .code_size = file_size,
      .code = code,
      .entrypoint = entrypoint,
      .format = format,
      .stage = stage,
  };
  SDL_GPUShader *shader = SDL_CreateGPUShader(context->device, &info);
  if (shader == nullptr) {
    SDL_Log("Unable to create shader: %s", SDL_GetError());
    SDL_free(code);
    return nullptr;
  }
  /* Done */
  SDL_free(code);
  return shader;
}

bool create_pipeline(struct Context *context) {
  /* Load shaders */
  SDL_GPUShader *vertex_shader = load_shader(context, "foo.vert");
  SDL_GPUShader *fragment_shader = load_shader(context, "foo.frag");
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

bool create_vertex_buffer(struct Context *context, struct Vertex *vertices,
                          Uint32 number_of_vertices) {
  /* Allocate memory */
  context->vertex_buffer_size = number_of_vertices;
  Uint32 buffer_size = number_of_vertices * sizeof(struct Vertex);
  /* Vertex buffer */
  SDL_GPUBufferCreateInfo vertex_buffer_create_info = {
      .usage = SDL_GPU_BUFFERUSAGE_VERTEX,
      .size = buffer_size,
  };
  context->vertex_buffer =
      SDL_CreateGPUBuffer(context->device, &vertex_buffer_create_info);
  if (context->vertex_buffer == nullptr) {
    SDL_Log("Unable to create vertex buffer: %s", SDL_GetError());
    return false;
  }
  /* Transfer buffer */
  SDL_GPUTransferBufferCreateInfo transfer_buffer_create_info = {
      .usage = SDL_GPU_TRANSFERBUFFERUSAGE_UPLOAD,
      .size = buffer_size,
  };
  SDL_GPUTransferBuffer *transfer_buffer = SDL_CreateGPUTransferBuffer(
      context->device, &transfer_buffer_create_info);
  if (transfer_buffer == nullptr) {
    SDL_Log("Unable to create transfer buffer: %s", SDL_GetError());
    return false;
  }

  /* Map transfer buffer to device */
  struct Vertex *transfer_data =
      SDL_MapGPUTransferBuffer(context->device, transfer_buffer, false);
  if (transfer_data == nullptr) {
    SDL_Log("Unable to map transfer buffer: %s", SDL_GetError());
    SDL_ReleaseGPUTransferBuffer(context->device, transfer_buffer);
    return false;
  }
  /* Copy data */
  SDL_memcpy(transfer_data, vertices, buffer_size);
  /* Unmap buffer */
  SDL_UnmapGPUTransferBuffer(context->device, transfer_buffer);
  /* Command buffer */
  SDL_GPUCommandBuffer *command_buffer =
      SDL_AcquireGPUCommandBuffer(context->device);
  if (command_buffer == nullptr) {
    SDL_Log("Unable to acquire command buffer: %s", SDL_GetError());
    return false;
  }
  /* Data location */
  SDL_GPUTransferBufferLocation buffer_location = {
      .transfer_buffer = transfer_buffer,
      .offset = 0,
  };
  SDL_GPUBufferRegion buffer_region = {
      .buffer = context->vertex_buffer,
      .offset = 0,
      .size = buffer_size,
  };

  /* Transfer data */
  SDL_GPUCopyPass *copy_pass = SDL_BeginGPUCopyPass(command_buffer);
  SDL_UploadToGPUBuffer(copy_pass, &buffer_location, &buffer_region, false);
  SDL_EndGPUCopyPass(copy_pass);
  if (!SDL_SubmitGPUCommandBuffer(command_buffer)) {
    SDL_Log("Unable to submit GPU command buffer: %s", SDL_GetError());
    return false;
  }
  /* Done */
  SDL_ReleaseGPUTransferBuffer(context->device, transfer_buffer);
  return true;
}

SDL_AppResult SDL_AppInit(void **appstate, int argc, char *argv[]) {
  SDL_Log("Initializing...");
  struct Context *context = calloc(1, sizeof(struct Context));
  *appstate = context;
  /* Filesystem */
  context->directory = SDL_GetCurrentDirectory();
  if (context->directory == nullptr) {
    SDL_Log("Unable to read current directory: %s", SDL_GetError());
    return SDL_APP_FAILURE;
  }
  SDL_Log("Current directory: %s", context->directory);
  /* Window */
  context->window = SDL_CreateWindow("Spud", 640, 480, SDL_WINDOW_RESIZABLE);
  if (context->window == nullptr) {
    SDL_Log("Unable to create window: %s", SDL_GetError());
    return SDL_APP_FAILURE;
  }
  /* GPU device */
  SDL_GPUShaderFormat shader_formats = SDL_GPU_SHADERFORMAT_SPIRV |
                                       SDL_GPU_SHADERFORMAT_DXIL |
                                       SDL_GPU_SHADERFORMAT_MSL;
  context->device = SDL_CreateGPUDevice(shader_formats, true, nullptr);
  if (!context->device) {
    SDL_Log("Unable to create device: %s", SDL_GetError());
    return SDL_APP_FAILURE;
  }
  SDL_Log("GPU: %s", SDL_GetGPUDeviceDriver(context->device));

  if (!SDL_ClaimWindowForGPUDevice(context->device, context->window)) {
    SDL_Log("Unable to claim window for device: %s", SDL_GetError());
    return SDL_APP_FAILURE;
  }

  if (!create_pipeline(context)) {
    SDL_Log("Unable to create pipeline: %s", SDL_GetError());
    return SDL_APP_FAILURE;
  }

  struct Vertex vertices[3] = {
      {-1.0f, -1.0f, 0.0f},
      {1.0f, -1.0f, 0.0f},
      {0.0f, 1.0f, 0.0f},
  };
  if (!create_vertex_buffer(context, vertices, 3)) {
    return SDL_APP_FAILURE;
  }

  return SDL_APP_CONTINUE;
}

SDL_AppResult SDL_AppEvent(void *appstate, SDL_Event *event) {
  /* On exit request */
  if (event->type == SDL_EVENT_QUIT)
    return SDL_APP_SUCCESS;
  /* On key down */
  if (event->type == SDL_EVENT_KEY_DOWN) {
    switch (event->key.key) {
    case SDLK_ESCAPE:
      return SDL_APP_SUCCESS;
    }
  }
  /* Nevermind */
  return SDL_APP_CONTINUE;
}

SDL_AppResult SDL_AppIterate(void *appstate) {
  struct Context *context = (struct Context *)appstate;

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

  if (swapchain_texture != NULL) {
    SDL_GPUColorTargetInfo color_target_info = {
        .texture = swapchain_texture,
        .clear_color = bg_color,
        .load_op = SDL_GPU_LOADOP_CLEAR,
        .store_op = SDL_GPU_STOREOP_STORE,
    };
    SDL_GPURenderPass *render_pass =
        SDL_BeginGPURenderPass(command_buffer, &color_target_info, 1, nullptr);

    SDL_BindGPUGraphicsPipeline(render_pass, context->pipeline);

    struct SDL_GPUBufferBinding vertexBuffers[1] = {
        {
            .buffer = context->vertex_buffer,
            .offset = 0,
        },
    };
    SDL_BindGPUVertexBuffers(render_pass, 0, vertexBuffers, 1);

    SDL_DrawGPUPrimitives(render_pass, context->vertex_buffer_size, 1, 0, 0);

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
  SDL_ReleaseWindowFromGPUDevice(context->device, context->window);
  SDL_DestroyGPUDevice(context->device);
  SDL_DestroyWindow(context->window);
  SDL_free((void *)context->directory);
  free(context);
  SDL_Log("Bye\n");
}
