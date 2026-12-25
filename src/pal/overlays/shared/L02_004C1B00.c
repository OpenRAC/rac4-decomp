/* cflags: -mno-split-addresses */
#include "pal/effect_0041B550.h"
#include "names/pal/game.h"

extern PalEffectQuad D_L02_002226D0;
extern void func_00474368(u8 *moby, s32 state, s32 arg2);
extern void func_004E2EF0(s32, s32, u8 *);
extern void func_0046C6B0(u8 *);

/* State 0 primes two fields; state 2 scales an effect by the moby float at +0x70. */
void func_L02_004C1B00(u8 *moby) {
    u8 state;
    f32 scale;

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
    scale = *(f32 *)(moby + 0x70);
    explosion_spawn(*(PalEffectQuad *)(moby + 0x10), PAL_COLORED_EFFECT_ARGS(scale * 5.0f), D_L02_002226D0);
    func_004E2EF0(1, 0, moby);
    func_0046C6B0(moby);
}
