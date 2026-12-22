#include "SDL3/SDL_log.h"
#include "SDL3_ttf/SDL_ttf.h"
#include <gui/font.h>
#include <stdlib.h>

struct Font *create_font(const char *filename, float size,
                         TTF_FontStyleFlags style) {
  struct Font *result = calloc(1, sizeof(struct Font));
  result->ttf_font = TTF_OpenFont(filename, size);
  if (result->ttf_font == nullptr) {
    SDL_Log("Unable to load font: %s", SDL_GetError());
    return nullptr;
  }
  TTF_SetFontHinting(result->ttf_font, TTF_HINTING_LIGHT_SUBPIXEL);
  TTF_SetFontStyle(result->ttf_font, style);
  return result;
}

void free_font(struct Font *font) {
  TTF_CloseFont(font->ttf_font);
  free(font);
}
