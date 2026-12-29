#include "SDL3/SDL_gpu.h"
#include "cglm/call/affine.h"
#include "cglm/call/cam.h"
#include "cglm/types.h"
#include <SDL3/SDL_log.h>
#include <core/sprite.h>
#include <stdlib.h>

constexpr int NUMBER_OF_VERTICES = 4;
constexpr int NUMBER_OF_INDICES = 6;

// struct Vertex2D vertices[NUMBER_OF_VERTICES] = {
//     {-0.5f, -0.5f, 0.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f},
//     {0.5f, -0.5f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f},
//     {0.5f, 0.5f, 1.0f, 0.0f, 1.0f, 1.0f, 1.0f, 1.0f},
//     {-0.5f, 0.5f, 0.0f, 0.0f, 1.0f, 1.0f, 1.0f, 1.0f},
// };

struct Vertex2D vertices[NUMBER_OF_VERTICES] = {
    {-500.0f, -500.0f, 0.0f, 1.0f, 255, 255, 255, 255},
    {500.0f, -500.0f, 1.0f, 1.0f, 255, 255, 255, 255},
    {500.0f, 500.0f, 1.0f, 0.0f, 255, 255, 255, 255},
    {-500.0f, 500.0f, 0.0f, 0.0f, 255, 255, 255, 255},
};

Uint32 indices[NUMBER_OF_INDICES] = {
    0, 1, 2, 0, 2, 3,
};

constexpr Uint32 VERTEX_BUFFER_SIZE =
    sizeof(struct Vertex2D) * NUMBER_OF_VERTICES;
constexpr Uint32 INDEX_BUFFER_SIZE = sizeof(Uint32) * NUMBER_OF_INDICES;

struct Sprite *create_sprite(SDL_GPUDevice *device,
                             SDL_GPUTransferBuffer *transfer_buffer,
                             SDL_GPUTexture *texture) {
  struct Sprite *result = calloc(1, sizeof(struct Sprite));
  *result = (struct Sprite){
      .texture = texture,
  };
  memcpy(result->vertices, vertices, sizeof(vertices));
  memcpy(result->indices, indices, sizeof(indices));

  /* Vertex buffer */
  result->vertex_buffer = SDL_CreateGPUBuffer(
      device, &(SDL_GPUBufferCreateInfo){.usage = SDL_GPU_BUFFERUSAGE_VERTEX,
                                         .size = VERTEX_BUFFER_SIZE});
  if (result->vertex_buffer == nullptr) {
    SDL_Log("Unable to create vertex buffer: %s", SDL_GetError());
    return nullptr;
  }
  /* Index buffer */
  result->index_buffer =
      SDL_CreateGPUBuffer(device, &(SDL_GPUBufferCreateInfo){
                                      .usage = SDL_GPU_BUFFERUSAGE_INDEX,
                                      .size = INDEX_BUFFER_SIZE,
                                  });
  if (result->index_buffer == nullptr) {
    SDL_Log("Unable to create index buffer: %s", SDL_GetError());
    return nullptr;
  }

  /* Copy data */
  unsigned char *data = SDL_MapGPUTransferBuffer(device, transfer_buffer, true);
  memcpy(data, result->vertices, VERTEX_BUFFER_SIZE);
  memcpy(data + VERTEX_BUFFER_SIZE, result->indices, INDEX_BUFFER_SIZE);
  SDL_UnmapGPUTransferBuffer(device, transfer_buffer);
  /* Acquire command buffer and copy pass */
  SDL_GPUCommandBuffer *command_buffer = SDL_AcquireGPUCommandBuffer(device);
  SDL_GPUCopyPass *copy_pass = SDL_BeginGPUCopyPass(command_buffer);
  /* Upload vertex buffer */
  SDL_UploadToGPUBuffer(copy_pass,
                        &(SDL_GPUTransferBufferLocation){
                            .transfer_buffer = transfer_buffer,
                            .offset = 0,
                        },
                        &(SDL_GPUBufferRegion){
                            .buffer = result->vertex_buffer,
                            .size = VERTEX_BUFFER_SIZE,
                            .offset = 0,
                        },
                        true);
  /* Upload index buffer */
  SDL_UploadToGPUBuffer(copy_pass,
                        &(SDL_GPUTransferBufferLocation){
                            .transfer_buffer = transfer_buffer,
                            .offset = VERTEX_BUFFER_SIZE,
                        },
                        &(SDL_GPUBufferRegion){
                            .buffer = result->index_buffer,
                            .size = INDEX_BUFFER_SIZE,
                            .offset = 0,
                        },
                        true);
  /* Submit commands */
  SDL_EndGPUCopyPass(copy_pass);
  if (SDL_SubmitGPUCommandBuffer(command_buffer) == false) {
    SDL_Log("Unable to submit command buffer for mesh upload: %s",
            SDL_GetError());
    return nullptr;
  }

  return result;
}

void render_sprite(struct Sprite *sprite, SDL_GPURenderPass *render_pass,
                   SDL_GPUSampler *sampler,
                   SDL_GPUCommandBuffer *command_buffer, float target_width,
                   float target_height, float x, float y) {
  /* Vertices */
  SDL_BindGPUVertexBuffers(
      render_pass, 0,
      &(SDL_GPUBufferBinding){.buffer = sprite->vertex_buffer, .offset = 0}, 1);
  /* Indices */
  SDL_BindGPUIndexBuffer(
      render_pass,
      &(SDL_GPUBufferBinding){.buffer = sprite->index_buffer, .offset = 0},
      SDL_GPU_INDEXELEMENTSIZE_32BIT);
  /* Textures */
  SDL_BindGPUFragmentSamplers(
      render_pass, 0,
      &(SDL_GPUTextureSamplerBinding){.texture = sprite->texture,
                                      .sampler = sampler},
      1);
  /* Vertex uniforms */
  mat4 ortho;
  glmc_ortho(0.0f, target_width, target_height, 0.0f, 0.0f, 1.0f, ortho);
  glmc_translate_x(ortho, x);
  glmc_translate_y(ortho, y);
  SDL_PushGPUVertexUniformData(command_buffer, 0, &ortho, sizeof(ortho));

  /* Draw call */
  SDL_DrawGPUIndexedPrimitives(render_pass, NUMBER_OF_INDICES, 1, 0, 0, 0);
}
