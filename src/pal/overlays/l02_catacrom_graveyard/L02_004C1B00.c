/* cflags: -mno-split-addresses */
#include "common.h"

typedef int u128 __attribute__((mode(TI)));

extern u128 D_002226D0;
extern void func_00474368(u8 *moby, s32 state, s32 arg2);
extern void func_004E2EF0(s32, s32, u8 *);
extern void func_0046C6B0(u8 *);
extern s32 func_0041B550(u128, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32,
                         s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32,
                         s32, s32, s32, s32, s32, s32, s32, s32, u128);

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
    func_0041B550(*(u128 *)(moby + 0x10), 0, 0x19, 0x14, 0x14, 0x14, 0x2D, 2,
                  scale * 5.0f, 0.0f, 0.0f, 2.0f, 0, 1, 0, 0, 0, 0, 0x80800, 0,
                  0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF, 0x3064FF, 0x7F60A0FF,
                  0x280000FF, 0x3064FF, 0, 0, 0, D_002226D0);
    func_004E2EF0(1, 0, moby);
    func_0046C6B0(moby);
}
