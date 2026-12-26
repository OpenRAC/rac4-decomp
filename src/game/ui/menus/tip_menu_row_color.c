#include "common.h"
#include "names/game.h"

// Returns one of two constants depending on whether the byte at arg0 is nonzero.
s32 tip_menu_row_color(u8 *arg0) {
    s32 r = 0x80404040;

    if (*arg0 == 0) {
        r = 0x80808080;
    }
    return r;
}
