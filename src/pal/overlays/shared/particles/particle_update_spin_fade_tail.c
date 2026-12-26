#include "common.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"

extern s32 timer_tick_pal(void *);
extern void particle_free(void *);

// When `timer_tick_pal` on the block at +0x20 returns 0, adds the block's float at +0x4 to the float
// at +0xC and, while the block's first word is below 5, sets the top byte of +0x4 to n * 127 / 5;
// otherwise calls `particle_free`.
void particle_update_spin_fade_tail(u8 *arg0) {
    s32 *timer = (s32 *)(arg0 + 0x20);
    s32 t;

    if (timer_tick_pal(timer) != 0) {
        particle_free(arg0);
        return;
    }
    t = timer[0];
    *(f32 *)(arg0 + 0xC) = *(f32 *)(arg0 + 0xC) + *(f32 *)&timer[1];
    if (t < 5) {
        *(s32 *)(arg0 + 4) = (*(s32 *)(arg0 + 4) & 0xFFFFFF) | (((t * 0x7F) / 5) << 24);
    }
}
