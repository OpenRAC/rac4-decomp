/* cflags: @divpad */
#include "common.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"

extern s32 timer_tick_pal(void *);
extern f32 angle_add_pal(f32, f32);
extern void particle_free(void *);

s32 D_0021ED0C = 0;

void particle_update_gray_fade(u8 *arg0) {
    s32 *timer = (s32 *)(arg0 + 0x20);
    s32 t;
    s32 total;
    s32 half;
    s32 alpha;
    f32 angle;

    if (timer_tick_pal(timer) != 0) {
        particle_free(arg0);
        return;
    }
    angle = angle_add_pal(*(f32 *)&timer[3], *(f32 *)&timer[2]);
    *(f32 *)&timer[3] = angle;
    t = *(s32 *)(arg0 + 0x20);
    arg0[8] = (s32)(angle * 128.0f / 3.1415927f) - 0x80;
    total = D_0021ED0C * 5 + 2;
    half = total / 6;
    if (half * 3 / 4 < t) {
        alpha = (timer[4] * (half - t) / (total / 24)) << 24;
    } else if (t < total / 24) {
        alpha = (timer[4] * t / (total / 24)) << 24;
    } else {
        alpha = timer[4] << 24;
    }
    if (arg0[3] == 0x48) {
        *(s32 *)(arg0 + 4) = alpha + 0x4F4F4F;
    } else {
        *(s32 *)(arg0 + 4) = alpha + 0x7F7F7F;
    }
}
