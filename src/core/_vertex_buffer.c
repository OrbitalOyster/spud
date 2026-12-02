#include "SDL3/SDL_gpu.h"
#include <SDL3/SDL_log.h>
#include <core/_vertex_buffer.h>

SDL_GPUBuffer *create_vertex_buffer(SDL_GPUDevice *device,
                                    struct Vertex *vertices,
                                    Uint32 number_of_vertices) {
  /* Allocate memory */
  Uint32 buffer_size = number_of_vertices * sizeof(struct Vertex);
  /* Vertex buffer */
  SDL_GPUBuffer *result =
      SDL_CreateGPUBuffer(device, &(SDL_GPUBufferCreateInfo){
                                      .usage = SDL_GPU_BUFFERUSAGE_VERTEX,
                                      .size = buffer_size,
                                  });
  if (result == nullptr) {
    SDL_Log("Unable to create vertex buffer: %s", SDL_GetError());
    return nullptr;
  }
  /* Transfer buffer */
  SDL_GPUTransferBuffer *transfer_buffer = SDL_CreateGPUTransferBuffer(
      device, &(SDL_GPUTransferBufferCreateInfo){
                  .usage = SDL_GPU_TRANSFERBUFFERUSAGE_UPLOAD,
                  .size = buffer_size,
              });
  if (transfer_buffer == nullptr) {
    SDL_Log("Unable to create transfer buffer: %s", SDL_GetError());
    return nullptr;
  }
  /* Map transfer buffer to device */
  struct Vertex *transfer_data =
      SDL_MapGPUTransferBuffer(device, transfer_buffer, false);
  if (transfer_data == nullptr) {
    SDL_Log("Unable to map transfer buffer: %s", SDL_GetError());
    SDL_ReleaseGPUTransferBuffer(device, transfer_buffer);
    return nullptr;
  }
  /* Copy data */
  SDL_memcpy(transfer_data, vertices, buffer_size);
  /* Unmap buffer */
  SDL_UnmapGPUTransferBuffer(device, transfer_buffer);
  /* Command buffer */
  SDL_GPUCommandBuffer *command_buffer = SDL_AcquireGPUCommandBuffer(device);
  if (command_buffer == nullptr) {
    SDL_Log("Unable to acquire command buffer: %s", SDL_GetError());
    return nullptr;
  }
  /* Data location */
  SDL_GPUTransferBufferLocation buffer_location = {
      .transfer_buffer = transfer_buffer,
      .offset = 0,
  };
  SDL_GPUBufferRegion buffer_region = {
      .buffer = result,
      .offset = 0,
      .size = buffer_size,
  };
  /* Transfer data */
  SDL_GPUCopyPass *copy_pass = SDL_BeginGPUCopyPass(command_buffer);
  SDL_UploadToGPUBuffer(copy_pass, &buffer_location, &buffer_region, false);
  SDL_EndGPUCopyPass(copy_pass);
  if (!SDL_SubmitGPUCommandBuffer(command_buffer)) {
    SDL_Log("Unable to submit GPU command buffer: %s", SDL_GetError());
    return nullptr;
  }
  /* Done */
  SDL_ReleaseGPUTransferBuffer(device, transfer_buffer);
  return result;
}
