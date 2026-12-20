#ifndef TEXT_H
#define TEXT_H

#include <SDL3/SDL_gpu.h>
#include <SDL3_ttf/SDL_ttf.h>
#include <geometry/mesh_2d.h>
#include <geometry/vertex_2d.h>

struct Text {
  TTF_Text *ttf_text;
  int number_of_sequences;
  struct Mesh2D **meshes;
  SDL_GPUTexture **textures;
};

struct Text *create_text(SDL_GPUDevice *device,
                         SDL_GPUTransferBuffer *transfer_buffer,
                         TTF_TextEngine *text_engine, TTF_Font *font,
                         const char *s);

#endif
