#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern s32 color_lighten_half(s32);
extern s32 color_darken_half(s32);
extern s32 color_brighten(s32);
typedef struct { s32 base_color; s32 bright_color; s32 dark_color; s32 c; } PaletteEntry;
extern PaletteEntry ui_palette_colors[];

/* Fills in any missing variants of the 11 palette colors: brightened, darkened and the one
   `color_lighten_half` makes. */
void ui_palette_init(void) {
    s32 i;

    for (i = 0; i < 11; i++) {
        if (ui_palette_colors[i].bright_color == 0) {
            ui_palette_colors[i].bright_color = color_brighten(ui_palette_colors[i].base_color);
        }
        if (ui_palette_colors[i].dark_color == 0) {
            ui_palette_colors[i].dark_color = color_darken_half(ui_palette_colors[i].base_color);
        }
        if (ui_palette_colors[i].c == 0) {
            ui_palette_colors[i].c = color_lighten_half(ui_palette_colors[i].base_color);
        }
    }
}
