/* cflags: -O2 -G8 -Wuninitialized */
#include "common.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"

/* The second argument carries a record address as a 32-bit word. */
s32 ribbon_draw(s32 *arg0, s32 arg1, s32 arg2, void *arg3, f32 arg4);
extern s32 draw_camera;
extern u8 player_tether_ribbon_style[];

/* Draws the two ribbons of the player tether from the beam data at pvars +0x20 and +0xA0. */
void player_tether_draw(void *moby)
{
    s32 beam;
    s32 next_beam;
    s32 left;

    left = 1;
    next_beam = *((s32 *) ((u8 *) moby + 0xAC)) + 0x20;
    do
    {
        beam = next_beam;
        next_beam += 0x80;
        ribbon_draw(&draw_camera, beam, 2, player_tether_ribbon_style, 1.0f);
        left -= 1;
    }
    while (left >= 0);
}
