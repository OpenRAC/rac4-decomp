#include "common.h"
#include "names/pal/game.h"

typedef int u128 __attribute__((mode(TI)));

extern u8 *func_0046C1F0(s32, s32);
extern void func_0047BC58(u8 *, s32, u128, s32, s32, s32, s32, s32, f32, f32, f32, f32, f32, f32, f32, f32, s32, s32, s32, s32);
extern void moby_delete(u8 *);

// Creates a class 0x1A53 moby, stores position at 0x10, passes arg1 and the five
// floats to func_0047BC58, then calls `moby_delete` on it.
void func_L01_00427880(u128 position, u128 arg1, f32 a, f32 b, f32 c, f32 d, f32 e) {
    u8 *moby = func_0046C1F0(0x1A53, 1);

    if (moby != NULL) {
        moby[0x30] = 0xFF;
        *(s16 *)(moby + 0x32) = 0xFF;
        moby[0x31] = 1;
        *(u128 *)(moby + 0x10) = position;
        moby[0x20] = 0;
        func_0047BC58(moby, 0x1F, arg1, 0xFF, 0xB4, 0, 0, 0x23, a, b, c, d, e, -1.0f, 1.0f, 1.0f, 0, 3, 0, 10);
        moby_delete(moby);
    }
}
