#include <core/text.h>
#include <stdlib.h>

struct Text *create_text(SDL_GPUDevice *device,
                         SDL_GPUTransferBuffer *transfer_buffer,
                         TTF_TextEngine *text_engine, TTF_Font *font,
                         const char *str) {
  struct Text *result = calloc(1, sizeof(struct Text));
  result->ttf_text = TTF_CreateText(text_engine, font, str, 0);
  if (result->ttf_text == nullptr) {
    SDL_Log("Unable to create text: %s", SDL_GetError());
    return nullptr;
  }
  TTF_GPUAtlasDrawSequence *seq = TTF_GetGPUTextDrawData(result->ttf_text);

  /* TODO: tmp */
  result->textures = calloc(2, sizeof(SDL_GPUTexture *));
  result->meshes = calloc(2, sizeof(struct Mesh2D *));

  for (TTF_GPUAtlasDrawSequence *s = seq; s != nullptr; s = s->next) {
    struct Vertex2D *text_mesh_vertices =
        calloc((size_t)s->num_vertices, sizeof(struct Vertex2D));
    Uint32 *text_mesh_indices = calloc((size_t)s->num_indices, sizeof(Uint32));

    result->textures[result->number_of_sequences] = s->atlas_texture;

    for (int i = 0; i < s->num_vertices; i++) {
      text_mesh_vertices[i] = (struct Vertex2D){
          .x = s->xy[i].x,
          .y = -s->xy[i].y,
          .u = s->uv[i].x,
          .v = s->uv[i].y,
      };

      if (s->atlas_texture == NULL) {
        text_mesh_vertices[i].u = -1.0f;
        text_mesh_vertices[i].v = -1.0f;
      }
    }
    memcpy(text_mesh_indices, s->indices,
           (size_t)s->num_indices * sizeof(Uint32));

    result->meshes[result->number_of_sequences] =
        create_mesh_2d(device, (Uint32)s->num_vertices, text_mesh_vertices,
                       (Uint32)s->num_indices, text_mesh_indices);

    // free(text_mesh_vertices);
    // free(text_mesh_indices);

    if (upload_mesh_2d(device, result->meshes[result->number_of_sequences],
                       transfer_buffer) == false) {
      SDL_Log("Unable to upload mesh: %s", SDL_GetError());
      return nullptr;
    }

    result->number_of_sequences++;
  }

  return result;
}
