#ifndef RENDER_PASS_H
#define RENDER_PASS_H

#include <SDL3/SDL_gpu.h>
#include <context.h>

constexpr SDL_FColor clear_color = {
    .r = 49.0f / 255.0f,
    .g = 50.f / 255.0f,
    .b = 68.f / 255.0f,
    .a = 1.0f,
};

SDL_GPURenderPass *create_render_pass(struct Context *context,
                                      SDL_GPUTexture *texture,
                                      SDL_GPUCommandBuffer *command_buffer,
                                      bool use_depth_buffer);

#endif
