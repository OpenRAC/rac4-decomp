/* cflags: -O2 -G0 -Wuninitialized */
#include "pal/render_context.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"

extern PalDrawParameters D_003A96F0;

/* Draws the weapon's two ribbon records at vars+0x60. */
void func_L01_004676F8(void *object)
{
    u8 *data = *(u8 **)((u8 *)object + 0xAC);

    ribbon_draw(&draw_camera, data + 0x60, 2, &D_003A96F0, 1.0f);
}
