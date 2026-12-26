#include "common.h"
#include "names/game.h"

extern s32 font_string_width(const char *, s32, f32);

/* Returns the width of a string at the given scale. */
s32 font_string_width_scaled(const char *text, s32 length, f32 scale) {
    return font_string_width(text, length, scale);
}
