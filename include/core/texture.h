#ifndef TEXTURE_H
#define TEXTURE_H

#include <SDL3/SDL_gpu.h>

SDL_GPUTexture *create_texture(SDL_GPUDevice *device, const char *path, int *w,
                               int *h);

#endif
