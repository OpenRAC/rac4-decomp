#include "common.h"
#include "names/game.h"

void font_register_default_fonts();                                  /* extern */

/* Calls `font_register_default_fonts` and returns its argument unchanged. */
s32 boot_register_fonts(s32 value) {
    font_register_default_fonts();
    return value;
}
