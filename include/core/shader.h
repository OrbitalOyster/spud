#ifndef SHADER_H
#define SHADER_H

#include <context.h>

SDL_GPUShader *load_shader(struct Context *context, char *filename,
                           Uint32 number_of_samplers);

#endif
