#ifndef LABEL_H
#define LABEL_H

#include <SDL3/SDL_gpu.h>
#include <SDL3_ttf/SDL_ttf.h>
#include <geometry/mesh_2d.h>
#include <geometry/vertex_2d.h>
#include <gui/font.h>

struct Label {
  TTF_Text *ttf_text;
  unsigned number_of_sequences;
  struct Mesh2D **meshes;
  SDL_GPUTexture **textures;
};

struct Label *create_label(SDL_GPUDevice *device,
                           SDL_GPUTransferBuffer *transfer_buffer,
                           TTF_TextEngine *text_engine, struct Font *font,
                           const char *s);

void free_label(struct SDL_GPUDevice *device, struct Label *label);

#endif
