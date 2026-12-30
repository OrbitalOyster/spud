#include <core/render_pass.h>

SDL_GPURenderPass *create_render_pass(struct Context *context,
                                      SDL_GPUTexture *target_texture,
                                      SDL_GPUCommandBuffer *command_buffer,
                                      bool use_depth_buffer) {
  SDL_GPUDepthStencilTargetInfo depth_target_info = {
      .texture = context->depth_texture,
      .clear_depth = 1.0f,
      .load_op = SDL_GPU_LOADOP_CLEAR,
      .store_op = SDL_GPU_STOREOP_DONT_CARE,
      .stencil_load_op = SDL_GPU_LOADOP_DONT_CARE,
      .stencil_store_op = SDL_GPU_STOREOP_DONT_CARE,
      .cycle = true};

  SDL_GPURenderPass *result =
      SDL_BeginGPURenderPass(command_buffer,
                             &(SDL_GPUColorTargetInfo){
                                 .texture = target_texture,
                                 .clear_color = clear_color,
                                 .load_op = SDL_GPU_LOADOP_CLEAR,
                                 .store_op = SDL_GPU_STOREOP_STORE,
                             },
                             1, &depth_target_info);
  return result;
}
