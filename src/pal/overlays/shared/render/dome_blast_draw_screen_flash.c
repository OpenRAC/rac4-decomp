/* cflags: -O2 -G8 -Wuninitialized */
#include "pal/display_overlay.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"

extern s32 quad_corners;

void dome_blast_draw_screen_flash(void)
{
    draw_display_overlay(&quad_corners);
}
