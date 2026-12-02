#include <core/mesh.h>

void upload_mesh(SDL_GPUDevice *device, struct Mesh *mesh) {
  /* Size */
  Uint32 vertex_buffer_size = mesh->number_of_vertices * sizeof(struct Vertex);
  Uint32 index_buffer_size = mesh->number_of_indices * sizeof(Uint32);
  /* Vertex buffer */
  mesh->vertex_buffer = SDL_CreateGPUBuffer(
      device, &(SDL_GPUBufferCreateInfo){.usage = SDL_GPU_BUFFERUSAGE_VERTEX,
                                         .size = vertex_buffer_size});
  /* Index buffer */
  mesh->index_buffer =
      SDL_CreateGPUBuffer(device, &(SDL_GPUBufferCreateInfo){
                                      .usage = SDL_GPU_BUFFERUSAGE_INDEX,
                                      .size = index_buffer_size,
                                  });
  /* Transfer buffer */
  SDL_GPUTransferBuffer *transfer_buffer = SDL_CreateGPUTransferBuffer(
      device, &(SDL_GPUTransferBufferCreateInfo){
                  .usage = SDL_GPU_TRANSFERBUFFERUSAGE_UPLOAD,
                  .size = vertex_buffer_size + index_buffer_size,
              });
  /* Copy data */
  Uint8 *data = SDL_MapGPUTransferBuffer(device, transfer_buffer, false);
  SDL_memcpy(data, mesh->vertices, vertex_buffer_size);
  SDL_memcpy(data + vertex_buffer_size, mesh->indices, index_buffer_size);
  SDL_UnmapGPUTransferBuffer(device, transfer_buffer);
  /* Acquire command buffer and copy pass */
  SDL_GPUCommandBuffer *command_buffer = SDL_AcquireGPUCommandBuffer(device);
  SDL_GPUCopyPass *copy_pass = SDL_BeginGPUCopyPass(command_buffer);
  /* Upload vertex buffer */
  SDL_UploadToGPUBuffer(copy_pass,
                        &(SDL_GPUTransferBufferLocation){
                            .offset = 0,
                            .transfer_buffer = transfer_buffer,
                        },
                        &(SDL_GPUBufferRegion){
                            .offset = 0,
                            .buffer = mesh->vertex_buffer,
                            .size = vertex_buffer_size,
                        },
                        false);
  /* Upload index buffer */
  SDL_UploadToGPUBuffer(copy_pass,
                        &(SDL_GPUTransferBufferLocation){
                            .offset = vertex_buffer_size,
                            .transfer_buffer = transfer_buffer,
                        },
                        &(SDL_GPUBufferRegion){
                            .offset = 0,
                            .buffer = mesh->index_buffer,
                            .size = index_buffer_size,
                        },
                        false);
  /* Submit commands */
  SDL_EndGPUCopyPass(copy_pass);
  SDL_SubmitGPUCommandBuffer(command_buffer);
  // Release the transfer buffer if this was a one-time static upload
  SDL_ReleaseGPUTransferBuffer(device, transfer_buffer);
}

void free_mesh(SDL_GPUDevice *device, struct Mesh *mesh) {
  SDL_ReleaseGPUBuffer(device, mesh->vertex_buffer);
  SDL_ReleaseGPUBuffer(device, mesh->index_buffer);
}
