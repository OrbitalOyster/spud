#ifndef GUI_FONT_H
#define GUI_FONT_H

#include <SDL3_ttf/SDL_ttf.h>

struct Font {
  TTF_Font *ttf_font;
};

struct Font *create_font(const char *filename, float size,
                         TTF_FontStyleFlags style);
void free_font(struct Font *font);

#endif
