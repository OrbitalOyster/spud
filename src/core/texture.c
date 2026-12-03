#include "SDL3/SDL_error.h"
#include "SDL3/SDL_log.h"
#include <SDL3_image/SDL_image.h>
#include <core/texture.h>

SDL_GPUTexture *create_texture(SDL_GPUDevice *device, const char *path, int *w,
                               int *h) {
  SDL_GPUCommandBuffer *command_buffer = SDL_AcquireGPUCommandBuffer(device);
  if (!command_buffer) {
    SDL_Log("Unable to acquire command buffer: %s", SDL_GetError());
    return nullptr;
  }
  SDL_GPUCopyPass *copy_pass = SDL_BeginGPUCopyPass(command_buffer);
  if (!copy_pass) {
    SDL_Log("Unable to acquire copy pass: %s", SDL_GetError());
    return nullptr;
  }
  SDL_GPUTexture *result = IMG_LoadGPUTexture(device, copy_pass, path, w, h);
  if (result == nullptr) {
    SDL_Log("Unable to load texture: %s", SDL_GetError());
  }
  SDL_EndGPUCopyPass(copy_pass);
  SDL_SubmitGPUCommandBuffer(command_buffer);
  return result;
}
