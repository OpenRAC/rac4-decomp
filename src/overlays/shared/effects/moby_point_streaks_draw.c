#include "common.h"
#include "names/levels.h"
s32 point_streaks_draw(f32, f32);                /* extern */

/* Draws the moby's point streaks, with both the width and the fade taken from the byte at +0xF2
   of its private data over 25. */
void moby_point_streaks_draw(void *moby) {
    f32 fade;

    fade = (f32) (*(u8 *)((u8 *)((*(void **)((u8 *)(moby) + 0xAC))) + 0xF2)) / 25.0f;
    point_streaks_draw(fade, fade);
}
