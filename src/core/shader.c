#include <SDL3/SDL_log.h>
#include <core/shader.h>
#include <stdio.h>

#define MAX_FILENAME 4096

SDL_GPUShader *load_shader(SDL_GPUDevice *device, char *filename,
                           Uint32 number_of_samplers,
                           Uint32 number_of_uniform_buffers) {
  /* Deduce shader stage (vertex or fragment) from filename */
  SDL_GPUShaderStage stage;
  if (strstr(filename, ".vert") != nullptr) {
    stage = SDL_GPU_SHADERSTAGE_VERTEX;
  } else if (strstr(filename, ".frag") != nullptr) {
    stage = SDL_GPU_SHADERSTAGE_FRAGMENT;
  } else {
    SDL_Log("Invalid shader filename: %s", filename);
    return nullptr;
  }
  /* Deduce format, entrypoint, file extension */
  SDL_GPUShaderFormat format = SDL_GPU_SHADERFORMAT_INVALID;
  char *entrypoint;
  char *extension;
  SDL_GPUShaderFormat backendFormats = SDL_GetGPUShaderFormats(device);
  if (backendFormats & SDL_GPU_SHADERFORMAT_SPIRV) {
    format = SDL_GPU_SHADERFORMAT_SPIRV;
    extension = ".spv";
    entrypoint = "main";
  } else if (backendFormats & SDL_GPU_SHADERFORMAT_MSL) {
    format = SDL_GPU_SHADERFORMAT_MSL;
    extension = ".msl";
    entrypoint = "main0";
  } else if (backendFormats & SDL_GPU_SHADERFORMAT_DXIL) {
    format = SDL_GPU_SHADERFORMAT_DXIL;
    extension = ".dxil";
    entrypoint = "main";
  } else {
    SDL_Log("No shaders for %s", SDL_GetGPUDeviceDriver(device));
    return nullptr;
  }
  /* Load shader code */
  char full_filename[MAX_FILENAME];
  /* TODO: Proper filesystem handling */
  snprintf(full_filename, sizeof(full_filename), "%s%s", filename, extension);
  SDL_Log("Loading shader %s", full_filename);
  size_t file_size;
  void *code = SDL_LoadFile(full_filename, &file_size);
  if (code == nullptr) {
    SDL_Log("Unable to load shader from file: %s", SDL_GetError());
    return nullptr;
  }
  /* Create actual shader */
  SDL_GPUShaderCreateInfo info = {.code_size = file_size,
                                  .code = code,
                                  .entrypoint = entrypoint,
                                  .format = format,
                                  .stage = stage,
                                  .num_samplers = number_of_samplers,
                                  .num_uniform_buffers =
                                      number_of_uniform_buffers};
  SDL_GPUShader *result = SDL_CreateGPUShader(device, &info);
  if (result == nullptr) {
    SDL_Log("Unable to create shader: %s", SDL_GetError());
    SDL_free(code);
    return nullptr;
  }
  /* Done */
  SDL_free(code);
  return result;
}
