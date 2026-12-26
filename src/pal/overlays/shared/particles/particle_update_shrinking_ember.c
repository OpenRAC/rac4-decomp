/* cflags: @divpad */
#include "common.h"
#include "pal/effect_bounds.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"

extern s32 timer_tick_short(void *);
extern void particle_free(void *);
extern s32 color_mix_pal(s32, s32, f32);

// Calls `particle_free` when a lane of the 128-bit vector at +0x10 is outside 2..1021 or
// `timer_tick_short` on the s16 at +0xA returns non-zero; otherwise scales the float at +0xC by 0.99 (word
// at +0x20 set) or 0.95 and sets +0x4 to `color_mix_pal`(0x30FFFFFF or 0x603F1008, +0x4, (t - 1) / t), t = the s16.
void particle_update_shrinking_ember(u8 *arg0) {
    s32 *data = (s32 *)(arg0 + 0x20);

    if ((u8)effect_outside_bounds(*(vu0_q *)(arg0 + 0x10)) || timer_tick_short(arg0 + 0xA) != 0) {
        particle_free(arg0);
        return;
    }
    if (data[0] != 0) {
        *(f32 *)(arg0 + 0xC) *= 0.99f;
        *(s32 *)(arg0 + 4) = color_mix_pal(0x30FFFFFF, *(s32 *)(arg0 + 4),
                                           (f32)(*(s16 *)(arg0 + 0xA) - 1) / (f32)*(s16 *)(arg0 + 0xA));
    } else {
        *(f32 *)(arg0 + 0xC) *= 0.95f;
        *(s32 *)(arg0 + 4) = color_mix_pal(0x603F1008, *(s32 *)(arg0 + 4),
                                           (f32)(*(s16 *)(arg0 + 0xA) - 1) / (f32)*(s16 *)(arg0 + 0xA));
    }
}
