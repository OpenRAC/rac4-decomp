/* cflags: -mno-split-addresses */
#include "pal/effect_0041B550.h"
#include "names/pal/game.h"
#include "names/pal/level_02.h"

extern PalEffectQuad zero_vector_l02;
extern void func_00474368(u8 *moby, s32 state, s32 arg2);

/* State 0 primes two fields and advances; state 2 emits one effect and advances. */
void func_L02_004C1948(u8 *moby) {
    u8 state;

    state = *(u8 *)(moby + 0x20);
    if (state == 0) {
        goto state0;
    }
    if (state == 2) {
        goto state2;
    }
    return;
state0:
    *(u8 *)(moby + 0x30) = 0xFF;
    *(u16 *)(moby + 0x32) = 0xFF;
    func_00474368(moby, 1, -1);
    return;
state2:
    explosion_spawn(*(PalEffectQuad *)(moby + 0x10), PAL_COLORED_EFFECT_ARGS(2.0f), zero_vector_l02);
    *(s32 *)(moby + 0x98) = 0;
    *(u8 *)(moby + 0x31) = 0;
    *(u16 *)(moby + 0x34) = (u16)(*(u16 *)(moby + 0x34) | 3);
    func_00474368(moby, 3, -1);
}
