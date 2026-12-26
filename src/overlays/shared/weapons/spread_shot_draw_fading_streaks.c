#include "common.h"
#include "names/levels.h"
s32 spread_shot_draw_streaks(f32, f32);                /* extern */

/* Draws the shot's streaks with its timer at +0xF6 (out of 15) as both strength values; the moby
   is passed through to the callee untouched. */
void spread_shot_draw_fading_streaks(void *moby) {
    f32 life;

    life = (f32) (*(u8 *)((u8 *)((*(void **)((u8 *)(moby) + 0xAC))) + 0xF6)) / 15.0f;
    spread_shot_draw_streaks(life, life);
}
