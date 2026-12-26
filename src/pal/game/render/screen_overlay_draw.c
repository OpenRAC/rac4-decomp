/* cflags: -O2 -G8 -Wuninitialized */
#include "pal/display_overlay.h"
#include "names/pal/game.h"

extern s32 D_00221370;

void screen_overlay_draw(void)
{
    draw_display_overlay(&D_00221370);
}
