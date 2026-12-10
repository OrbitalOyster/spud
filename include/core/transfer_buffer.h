#ifndef TRANSFER_BUFFER
#define TRANSFER_BUFFER

#include <SDL3/SDL_gpu.h>

SDL_GPUTransferBuffer *create_transfer_buffer(SDL_GPUDevice *device,
                                              Uint32 size);
void free_transfer_buffer(SDL_GPUDevice *device,
                          SDL_GPUTransferBuffer *transfer_buffer);

#endif
