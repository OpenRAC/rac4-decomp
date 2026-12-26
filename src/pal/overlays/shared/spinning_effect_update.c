#include "common.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"

extern f32 angle_add_pal(f32, f32);
extern s32 timer_tick_short(void *);
extern void moby_delete_pal(u8 *);

// Scales +0x70 by the remaining part of the timer at +0x1C, spins the three angles at +0xF0,
// deletes the object when the timer runs out, else fades +0x23 in over the first half.
void spinning_effect_update(u8 *arg0) {
    u8 *vars = *(u8 **)(arg0 + 0xAC);
    s32 half;

    *(f32 *)(arg0 + 0x70) = (f32)(*(s32 *)(vars + 0x14) - *(s16 *)(vars + 0x1C)) * *(f32 *)(vars + 0x18) /
                            (f32)*(s32 *)(vars + 0x14);
    *(f32 *)(arg0 + 0xF0) = angle_add_pal(*(f32 *)(arg0 + 0xF0), 0.06283186f);
    *(f32 *)(arg0 + 0xF4) = angle_add_pal(*(f32 *)(arg0 + 0xF4), 0.06283186f);
    *(f32 *)(arg0 + 0xF8) = angle_add_pal(*(f32 *)(arg0 + 0xF8), 0.06283186f);
    if (timer_tick_short(vars + 0x1C) != 0) {
        moby_delete_pal(arg0);
        return;
    }
    half = *(s32 *)(vars + 0x14) / 2;
    if (*(s16 *)(vars + 0x1C) < half) {
        arg0[0x23] = *(s16 *)(vars + 0x1C) * *(s16 *)(vars + 0x1E) / half;
    }
}
