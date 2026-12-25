#include "common.h"
#include "names/pal/levels.h"

extern void point_streaks_draw(f32, f32);

// Passes the linked object's byte at +0xF2, divided by 21, to `point_streaks_draw` as both arguments.
void func_L01_0040B0B8(void *arg0) {
    f32 scale = (f32)(*(u8 **)((u8 *)arg0 + 0xAC))[0xF2] / 21.0f;
    point_streaks_draw(scale, scale);
}
