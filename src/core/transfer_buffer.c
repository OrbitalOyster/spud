#include <core/transfer_buffer.h>

SDL_GPUTransferBuffer *create_transfer_buffer(SDL_GPUDevice *device,
                                              Uint32 size) {
  SDL_GPUTransferBuffer *result = SDL_CreateGPUTransferBuffer(
      device, &(SDL_GPUTransferBufferCreateInfo){
                  .usage = SDL_GPU_TRANSFERBUFFERUSAGE_UPLOAD,
                  .size = size,
              });
  return result;
}

void free_transfer_buffer(SDL_GPUDevice *device,
                          SDL_GPUTransferBuffer *transfer_buffer) {
  SDL_ReleaseGPUTransferBuffer(device, transfer_buffer);
}
