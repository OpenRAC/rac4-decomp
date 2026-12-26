/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/level_02.h"

typedef int PalEffectQuad __attribute__((mode(TI)));

s32 func_L02_003CA338(PalEffectQuad, s32, s32, s32, s32, s32, s32, s32,
                      f32, f32, f32, f32, s32, s32, s32, s32, s32, s32, s32, s32,
                      s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32,
                      PalEffectQuad);

#define EFFECT_COLORED_ARGS(scale) \
    0, 0x19, 0x14, 0x14, 0x14, 0x2D, 2, (scale), 0.0f, 0.0f, 2.0f, \
    0, 1, 0, 0, 0, 0, 0x80800, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, \
    0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0, 0, 0

extern PalEffectQuad zero_vector_l02;
extern void func_L02_00544188(u8 *moby, s32 state, s32 arg2);

/* State 0 primes two fields and advances; state 2 emits one effect and advances. */
void func_L02_004BFD80(u8 *moby) {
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
    func_L02_00544188(moby, 1, -1);
    return;
state2:
    func_L02_003CA338(*(PalEffectQuad *)(moby + 0x10), EFFECT_COLORED_ARGS(2.0f), zero_vector_l02);
    *(s32 *)(moby + 0x98) = 0;
    *(u8 *)(moby + 0x31) = 0;
    *(u16 *)(moby + 0x34) = (u16)(*(u16 *)(moby + 0x34) | 3);
    func_L02_00544188(moby, 3, -1);
}
