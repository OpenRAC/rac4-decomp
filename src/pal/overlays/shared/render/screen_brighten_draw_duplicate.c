/* cflags: -O2 -G8 -Wuninitialized */
#include "pal/display_overlay.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"

extern s32 quad_corners;

/* Adds mid gray over the whole screen with additive blending. */
void screen_brighten_draw_duplicate(void)
{
    draw_display_overlay(&quad_corners);
}
