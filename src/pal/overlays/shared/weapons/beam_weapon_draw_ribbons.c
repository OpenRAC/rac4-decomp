/* cflags: -O2 -G0 -Wuninitialized */
#include "pal/render_context.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"

extern PalDrawParameters beam_ribbon_params;

/* Draws the weapon's two ribbon records at vars+0x60. */
void beam_weapon_draw_ribbons(void *object)
{
    u8 *data = *(u8 **)((u8 *)object + 0xAC);

    ribbon_draw(&draw_camera, data + 0x60, 2, &beam_ribbon_params, 1.0f);
}
