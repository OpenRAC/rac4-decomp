#include "common.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"

extern s32 timer_tick_pal(void *);
extern void particle_free(void *);
extern void platform_carry_point(void *, void *, s32);

// Unless `timer_tick_pal` on the block at +0x20 returns non-zero (then it calls `particle_free`), calls
// `platform_carry_point` on +0x10, adds the block's float at +0x4 to the float at +0xC and, while the
// block's first word is below 5, sets the top byte of +0x4 to n * 127 / 5.
void particle_update_carried_fade_tail(u8 *arg0) {
    s32 *timer = (s32 *)(arg0 + 0x20);
    s32 t;

    if (timer_tick_pal(timer) != 0) {
        particle_free(arg0);
        return;
    }
    platform_carry_point(arg0 + 0x10, arg0 + 0x10, 0);
    t = timer[0];
    *(f32 *)(arg0 + 0xC) = *(f32 *)(arg0 + 0xC) + *(f32 *)&timer[1];
    if (t < 5) {
        *(s32 *)(arg0 + 4) = (*(s32 *)(arg0 + 4) & 0xFFFFFF) | (((t * 0x7F) / 5) << 24);
    }
}
