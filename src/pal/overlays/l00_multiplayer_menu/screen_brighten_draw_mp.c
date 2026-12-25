/* cflags: -O2 -G8 -Wuninitialized */
#include "pal/display_overlay.h"
#include "names/pal/levels.h"

extern void *D_L00_00222350;

void screen_brighten_draw_mp(void)
{
    draw_display_overlay(&D_L00_00222350);
}
