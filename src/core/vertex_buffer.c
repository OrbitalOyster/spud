#include <core/vertex_buffer.h>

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
