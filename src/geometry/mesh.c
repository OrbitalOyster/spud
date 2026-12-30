#include "SDL3/SDL_gpu.h"
#include "SDL3/SDL_stdinc.h"
#include <SDL3/SDL_log.h>
#include <cglm/call/mat4.h>
#include <geometry/mesh.h>
#include <stdlib.h>

struct Mesh *create_mesh(SDL_GPUDevice *device, Uint32 number_of_vertices,
                         void *vertices, Uint32 vertex_size,
                         Uint32 number_of_indices, Uint32 *indices) {
  struct Mesh *result = calloc(1, sizeof(struct Mesh));
  *result = (struct Mesh){
      .number_of_vertices = number_of_vertices,
      .vertices = vertices,
      .number_of_indices = number_of_indices,
      .indices = indices,
  };
  glmc_mat4_identity(result->model);
  /* Size */
  result->vertex_buffer_size = result->number_of_vertices * vertex_size;
  result->index_buffer_size = result->number_of_indices * sizeof(Uint32);
  /* Vertex buffer */
  result->vertex_buffer = SDL_CreateGPUBuffer(
      device, &(SDL_GPUBufferCreateInfo){.usage = SDL_GPU_BUFFERUSAGE_VERTEX,
                                         .size = result->vertex_buffer_size});
  if (result->vertex_buffer == nullptr) {
    SDL_Log("Unable to create vertex buffer for mesh: %s", SDL_GetError());
    return nullptr;
  }
  /* Index buffer */
  result->index_buffer =
      SDL_CreateGPUBuffer(device, &(SDL_GPUBufferCreateInfo){
                                      .usage = SDL_GPU_BUFFERUSAGE_INDEX,
                                      .size = result->index_buffer_size,
                                  });
  if (result->index_buffer == nullptr) {
    SDL_Log("Unable to create index buffer for mesh: %s", SDL_GetError());
    return nullptr;
  }
  /* Done */
  return result;
}

bool upload_mesh(SDL_GPUDevice *device, struct Mesh *mesh,
                 SDL_GPUTransferBuffer *transfer_buffer) {
  /* Copy data */
  unsigned char *data = SDL_MapGPUTransferBuffer(device, transfer_buffer, true);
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
                        true);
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
                        true);
  /* Submit commands */
  SDL_EndGPUCopyPass(copy_pass);
  if (SDL_SubmitGPUCommandBuffer(command_buffer) == false) {
    SDL_Log("Unable to submit command buffer for mesh upload: %s",
            SDL_GetError());
    return false;
  } else
    return true;
}

void render_mesh(SDL_GPURenderPass *render_pass, struct Mesh *mesh,
                 SDL_GPUTexture *texture, SDL_GPUSampler *sampler,
                 void *vertex_uniforms, Uint32 size_of_vertex_uniforms,
                 void *fragment_uniforms, Uint32 size_of_fragment_uniforms,
                 SDL_GPUCommandBuffer *command_buffer) {
  /* Vertices */
  SDL_BindGPUVertexBuffers(
      render_pass, 0,
      &(SDL_GPUBufferBinding){.buffer = mesh->vertex_buffer, .offset = 0}, 1);
  /* Indices */
  SDL_BindGPUIndexBuffer(
      render_pass,
      &(SDL_GPUBufferBinding){.buffer = mesh->index_buffer, .offset = 0},
      SDL_GPU_INDEXELEMENTSIZE_32BIT);
  /* Textures */
  SDL_BindGPUFragmentSamplers(
      render_pass, 0,
      &(SDL_GPUTextureSamplerBinding){.texture = texture, .sampler = sampler},
      1);
  // /* Vertex uniforms */
  // struct VertexUniform vu2;
  // glmc_mat4_copy(mesh->model, vu2.model);
  // get_vp(context->camera,
  //        (float)context->window_width / (float)context->window_height,
  //        &vu2.vp);
  // SDL_PushGPUVertexUniformData(command_buffer, 0, &vu2,
  //                              sizeof(struct VertexUniform));
  // /* Fragment uniforms */
  // SDL_PushGPUFragmentUniformData(
  //     command_buffer, 0,
  //     &(struct FragmentUniforms){
  //         .tint = {0.5f, 1.0f, 0.5f},
  //         .camera_position = {*context->camera->position},
  //     },
  //     sizeof(struct FragmentUniforms));

  SDL_PushGPUVertexUniformData(command_buffer, 0, vertex_uniforms,
                               size_of_vertex_uniforms);
  SDL_PushGPUFragmentUniformData(command_buffer, 0, fragment_uniforms,
                                 size_of_fragment_uniforms);

  SDL_DrawGPUIndexedPrimitives(render_pass, mesh->number_of_indices, 1, 0, 0,
                               0);
}

void free_mesh(SDL_GPUDevice *device, struct Mesh *mesh) {
  SDL_ReleaseGPUBuffer(device, mesh->vertex_buffer);
  SDL_ReleaseGPUBuffer(device, mesh->index_buffer);
  free(mesh);
}
