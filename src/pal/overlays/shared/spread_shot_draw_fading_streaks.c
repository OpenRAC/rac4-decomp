#include "common.h"
#include "names/pal/levels.h"

extern void spread_shot_draw_streaks(f32, f32);

// Passes the linked object's byte at +0xF6, divided by 12, to `spread_shot_draw_streaks` as both arguments.
void spread_shot_draw_fading_streaks(void *arg0) {
    f32 scale = (f32)(*(u8 **)((u8 *)arg0 + 0xAC))[0xF6] / 12.0f;
    spread_shot_draw_streaks(scale, scale);
}
