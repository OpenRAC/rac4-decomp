#include "common.h"
#include "names/game.h"

extern s32 func_00454780(const char *, s32, f32);

/* Measures the width of a string at the given scale. The result of the measurement is not passed
   back by this code. */
void font_string_width_scaled(const char *text, s32 length, f32 scale) {
    func_00454780(text, length, scale);
}
