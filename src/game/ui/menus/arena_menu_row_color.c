#include "common.h"
#include "names/game.h"

extern s32 ui_palette_get_color(s32, s32);

// Returns a colour code from the flag bytes at arg0[0], arg0[1] and arg0[2] and the flag arg1; calls `ui_palette_get_color` with 4 and 3 in one case.
s32 arena_menu_row_color(u8 *arg0, s32 arg1) {
    if (arg0[0] != 0) {
        return 0x80808080;
    }
    if (arg1 != 0) {
        return 0x80D0D0D0;
    }
    if (arg0[2] == 0) {
        return (arg0[1] == 0) ? 0x80808080 : 0x80D0D0D0;
    } else {
        return ui_palette_get_color(4, 3);
    }
}
