#ifndef GUI_LABEL_H
#define GUI_LABEL_H

#include <SDL3/SDL_gpu.h>
#include <SDL3/SDL_pixels.h>
#include <SDL3_ttf/SDL_ttf.h>
#include <geometry/mesh.h>
#include <geometry/vertex_2d.h>
#include <gui/font.h>

struct Label {
  TTF_Text *ttf_text;
  SDL_Color color;
  unsigned number_of_sequences;
  struct GenericMesh **meshes;
  SDL_GPUTexture **textures;
};

bool update_label_geometry(SDL_GPUDevice *device,
                           SDL_GPUTransferBuffer *transfer_buffer,
                           struct Label *label);
struct Label *create_label(TTF_TextEngine *text_engine, struct Font *font,
                           SDL_Color color, const char *str);
void render_label(struct Label *label, SDL_GPURenderPass *render_pass,
                  SDL_GPUSampler *sampler, SDL_GPUCommandBuffer *command_buffer,
                  float target_width, float target_height, float x, float y);
void free_label(struct SDL_GPUDevice *device, struct Label *label);

#endif
