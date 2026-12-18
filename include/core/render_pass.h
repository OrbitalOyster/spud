#ifndef RENDER_PASS_H
#define RENDER_PASS_H

#include <SDL3/SDL_gpu.h>
#include <context.h>

constexpr SDL_FColor clear_color = {
    .r = 0.6f,
    .g = 0.7f,
    .b = 0.8f,
    .a = 1.0f,
};

SDL_GPURenderPass *create_render_pass(struct Context *context,
                                      SDL_GPUTexture *texture,
                                      SDL_GPUCommandBuffer *command_buffer);

#endif
