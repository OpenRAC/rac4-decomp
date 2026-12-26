#include "common.h"
#include "names/game.h"

/* Control-flow reference: OpenRAC/OpenRAC 73f725bf54bb1bf6d8b9bb5b1511ed00d551fbde,
 * games/rac3/ntsc/src/frontbin/3896E8.c:func_0038C840.
 * Reconstructed against RAC4 PAL retail. */
extern void font_draw_string(f32, f32, f32, f32, u64, const char *, s32, s32, s32, u64, f32, f32);
/* Draws a left-aligned string at a position with one scale for both axes. */
void font_draw_scaled(u64 color, const char *text, s32 length, f32 x, f32 y, f32 scale)
{
    font_draw_string(x, y, scale, scale, color, text, length, 0, 0, 0x80000000ULL, 0.0f, 0.0f);
}
