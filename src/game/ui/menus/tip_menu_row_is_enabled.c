#include "common.h"
#include "names/game.h"

/* Returns the byte at the pointer with its low bit flipped. */
s32 tip_menu_row_is_enabled(u8 *arg0) {
    return *arg0 ^ 1;
}
