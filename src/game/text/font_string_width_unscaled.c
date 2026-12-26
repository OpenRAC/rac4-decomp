#include "common.h"
#include "names/game.h"

extern s32 font_string_width(const char *, s32, f32);

/* Measures the width of a string at scale 1. The result of the measurement is not passed back by
   this code. */
void font_string_width_unscaled(const char *text, s32 length)
{
    font_string_width(text, length, 1.0f);
}
