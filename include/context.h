#ifndef CONTEXT_H
#define CONTEXT_H

#include <SDL3/SDL.h>

struct Context {
	const char *directory;
	SDL_Window *window;
	SDL_GPUDevice* device;
	SDL_GPUGraphicsPipeline *pipeline;
};

#endif
