#include <gui/label.h>
#include <stdlib.h>

static unsigned get_number_of_sequences(TTF_GPUAtlasDrawSequence *sequence) {
  unsigned result = 0;
  for (TTF_GPUAtlasDrawSequence *s = sequence; s != nullptr; s = s->next) {
    result++;
  }
  return result;
}

bool update_label_geometry(SDL_GPUDevice *device,
                           SDL_GPUTransferBuffer *transfer_buffer,
                           struct Label *label) {
  /* Free existing data */
  for (unsigned n = 0; n < label->number_of_sequences; n++) {
    free_mesh_2d(device, label->meshes[n]);
  }
  free(label->textures);
  free(label->meshes);

  TTF_GPUAtlasDrawSequence *sequence = TTF_GetGPUTextDrawData(label->ttf_text);
  sequence = TTF_GetGPUTextDrawData(label->ttf_text);

  if (sequence == nullptr) {
    SDL_Log("Unable to get ttf sequence: %s", SDL_GetError());
    return false;
  }
  label->number_of_sequences = get_number_of_sequences(sequence);
  label->textures =
      calloc(label->number_of_sequences, sizeof(SDL_GPUTexture *));
  label->meshes = calloc(label->number_of_sequences, sizeof(struct Mesh2D *));
  unsigned n = 0;
  /* For every text sequence */
  for (TTF_GPUAtlasDrawSequence *s = sequence; s != nullptr; s = s->next) {
    struct Vertex2D *vertices =
        calloc((size_t)s->num_vertices, sizeof(struct Vertex2D));
    Uint32 *indices = calloc((size_t)s->num_indices, sizeof(int));
    label->textures[n] = s->atlas_texture;
    /* Copy vertices */
    for (int i = 0; i < s->num_vertices; i++) {
      vertices[i] = (struct Vertex2D){
          .x = s->xy[i].x,
          .y = -s->xy[i].y,
          .u = s->uv[i].x,
          .v = s->uv[i].y,
          .r = label->color.r,
          .g = label->color.g,
          .b = label->color.b,
          .a = label->color.a,
      };
      // SDL_Log("x: %f y: %f u: %f v: %f", vertices[i].x, vertices[i].y,
      // vertices[i].u, vertices[i].v);
      /* Set uv coordinates to -1 for solid fill */
      if (s->atlas_texture == nullptr) {
        vertices[i].u = -1.0f;
        vertices[i].v = -1.0f;
      }
    }
    /* Copy indices */
    memcpy(indices, s->indices, (size_t)s->num_indices * sizeof(int));
    label->meshes[n] = create_mesh_2d(device, (Uint32)s->num_vertices, vertices,
                                      (Uint32)s->num_indices, indices);
    /* Upload */
    if (upload_mesh_2d(device, label->meshes[n], transfer_buffer) == false) {
      SDL_Log("Unable to upload mesh: %s", SDL_GetError());
      return false;
    }
    /* Free tmp pointers (?) */
    free(vertices);
    free(indices);
    n++;
  }
  return true;
}

struct Label *create_label(TTF_TextEngine *text_engine, struct Font *font,
                           SDL_Color color, const char *str) {
  struct Label *result = calloc(1, sizeof(struct Label));
  /* TTF text */
  result->ttf_text = TTF_CreateText(text_engine, font->ttf_font, str, 0);
  if (result->ttf_text == nullptr) {
    SDL_Log("Unable to create text: %s", SDL_GetError());
    return nullptr;
  }
  /* Color */
  result->color = (SDL_Color){color.r, color.g, color.b, color.a};
  TTF_SetTextColor(result->ttf_text, color.r, color.g, color.b, color.a);
  /* Done */
  return result;
}

void free_label(struct SDL_GPUDevice *device, struct Label *label) {
  for (unsigned n = 0; n < label->number_of_sequences; n++) {
    free_mesh_2d(device, label->meshes[n]);
  }
  free(label->meshes);
  free(label->textures);
  TTF_DestroyText(label->ttf_text);
  free(label);
}
