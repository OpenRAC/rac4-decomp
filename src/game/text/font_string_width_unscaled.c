#include "common.h"
#include "names/game.h"

extern s32 func_00454780(const char *, s32, f32);

/* Measures the width of a string at scale 1. The result of the measurement is not passed back by
   this code. */
void font_string_width_unscaled(const char *text, s32 length)
{
    func_00454780(text, length, 1.0f);
}
