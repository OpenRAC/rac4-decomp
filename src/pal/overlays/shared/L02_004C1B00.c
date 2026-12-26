/* cflags: -mno-split-addresses */
#include "pal/effect_0041B550.h"
#include "names/pal/game.h"
#include "names/pal/level_02.h"

extern PalEffectQuad zero_vector_l02;
extern void func_00474368(u8 *moby, s32 state, s32 arg2);
extern void sound_play_moby_pal(s32, s32, u8 *);
extern void moby_delete_pal(u8 *);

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
    explosion_spawn(*(PalEffectQuad *)(moby + 0x10), PAL_COLORED_EFFECT_ARGS(scale * 5.0f), zero_vector_l02);
    sound_play_moby_pal(1, 0, moby);
    moby_delete_pal(moby);
}
