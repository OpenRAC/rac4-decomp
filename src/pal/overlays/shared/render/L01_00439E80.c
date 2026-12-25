/* cflags: -O2 -G8 -Wuninitialized */
#include "pal/display_overlay.h"
#include "names/pal/level_01.h"

extern s32 quad_corners;

/* Adds mid gray over the whole screen with additive blending. */
void func_L01_00439E80(void)
{
    draw_display_overlay(&quad_corners);
}
