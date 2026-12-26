#include "common.h"
#include "names/levels.h"
/* Returns one of two colors, chosen by the low bit of the flag, with its alpha scaled by 1 -
   step * 0.125. */
u32 exploding_shot_ring_color_eighths(s32 step, u32 flag) {
    u32 color = (flag & 1) ? 0x40204080 : 0x40808080;
    f32 alpha_scale = 1.0f - (f32)step * 0.125f;
    return ((u32)(s32)((f32)(color >> 24) * alpha_scale) << 24) | (color & 0xFFFFFF);
}
