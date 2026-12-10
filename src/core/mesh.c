#include <SDL3/SDL_log.h>
#include <core/mesh.h>

bool create_mesh(SDL_GPUDevice *device, struct Mesh *mesh) {
  /* Size */
  mesh->vertex_buffer_size = mesh->number_of_vertices * sizeof(struct Vertex);
  mesh->index_buffer_size = mesh->number_of_indices * sizeof(Uint32);
  /* Vertex buffer */
  mesh->vertex_buffer = SDL_CreateGPUBuffer(
      device, &(SDL_GPUBufferCreateInfo){.usage = SDL_GPU_BUFFERUSAGE_VERTEX,
                                         .size = mesh->vertex_buffer_size});
  if (mesh->vertex_buffer == nullptr) {
    SDL_Log("Unable to create vertex buffer for mesh: %s", SDL_GetError());
    return false;
  }
  /* Index buffer */
  mesh->index_buffer =
      SDL_CreateGPUBuffer(device, &(SDL_GPUBufferCreateInfo){
                                      .usage = SDL_GPU_BUFFERUSAGE_INDEX,
                                      .size = mesh->index_buffer_size,
                                  });
  if (mesh->index_buffer == nullptr) {
    SDL_Log("Unable to create index buffer for mesh: %s", SDL_GetError());
    return false;
  }
  /* Done */
  return true;
}

bool upload_mesh(SDL_GPUDevice *device, struct Mesh *mesh,
                 SDL_GPUTransferBuffer *transfer_buffer) {
  /* Copy data */
  unsigned char *data =
      SDL_MapGPUTransferBuffer(device, transfer_buffer, false);
  memcpy(data, mesh->vertices, mesh->vertex_buffer_size);
  memcpy(data + mesh->vertex_buffer_size, mesh->indices,
         mesh->index_buffer_size);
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
                            .buffer = mesh->vertex_buffer,
                            .size = mesh->vertex_buffer_size,
                            .offset = 0,
                        },
                        false);
  /* Upload index buffer */
  SDL_UploadToGPUBuffer(copy_pass,
                        &(SDL_GPUTransferBufferLocation){
                            .transfer_buffer = transfer_buffer,
                            .offset = mesh->vertex_buffer_size,
                        },
                        &(SDL_GPUBufferRegion){
                            .buffer = mesh->index_buffer,
                            .size = mesh->index_buffer_size,
                            .offset = 0,
                        },
                        false);
  /* Submit commands */
  SDL_EndGPUCopyPass(copy_pass);
  if (SDL_SubmitGPUCommandBuffer(command_buffer) == false) {
    SDL_Log("Unable to submit command buffer for mesh upload: %s",
            SDL_GetError());
    return false;
  } else
    return true;
}

void free_mesh(SDL_GPUDevice *device, struct Mesh *mesh) {
  SDL_ReleaseGPUBuffer(device, mesh->vertex_buffer);
  SDL_ReleaseGPUBuffer(device, mesh->index_buffer);
}
