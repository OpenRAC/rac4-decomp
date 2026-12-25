/* cflags: -O2 -G8 -Wuninitialized */
#include "pal/display_overlay.h"
#include "names/pal/level_01.h"

extern s32 quad_corners;

void func_L01_00466278(void)
{
    draw_display_overlay(&quad_corners);
}
