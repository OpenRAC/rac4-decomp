#include "common.h"
#include "names/levels.h"
s32 moby_draw_front_glow(void *, f32);             /* extern */
s32 energy_ball_draw();                        /* extern */

/* Runs the glow draw `energy_ball_draw`, then draws the front glow of the moby with a strength
   that falls from 1 to 0 as the data count at +0x14 goes from 90 to 100. */
void energy_ball_draw_fading(void *moby) {
    f32 fade;

    fade = 1.0f - ((f32) ((*(s32 *)((u8 *)((*(void **)((u8 *)(moby) + 0xAC))) + 0x14)) - 0x5A) / 10.0f);
    energy_ball_draw();
    moby_draw_front_glow(moby, fade);
}
