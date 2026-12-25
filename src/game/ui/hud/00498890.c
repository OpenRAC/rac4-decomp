#include "common.h"
#include "names/game.h"

extern s32 func_004986E0(s32);
extern s32 func_00498708(s32);
extern s32 color_brighten(s32);
typedef struct { s32 base_color; s32 bright_color; s32 dark_color; s32 c; } PaletteEntry;
extern PaletteEntry D_003D8D30[];

/* Fills in any missing variants of the 11 palette colors: brightened, darkened and the one
   func_004986E0 makes. */
void func_00498890(void) {
    s32 i;

    for (i = 0; i < 11; i++) {
        if (D_003D8D30[i].bright_color == 0) {
            D_003D8D30[i].bright_color = color_brighten(D_003D8D30[i].base_color);
        }
        if (D_003D8D30[i].dark_color == 0) {
            D_003D8D30[i].dark_color = func_00498708(D_003D8D30[i].base_color);
        }
        if (D_003D8D30[i].c == 0) {
            D_003D8D30[i].c = func_004986E0(D_003D8D30[i].base_color);
        }
    }
}
