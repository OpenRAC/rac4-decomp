#include "common.h"

typedef int u128 __attribute__((mode(TI)));

extern s32 func_L01_004289F0(u128 *, u128 *, void *, s32, s32 *, s32, u32, f32, f32);
extern void func_L01_00428BB0(s32, s32);
extern void func_L01_00428BF0(s32, s32);
extern void func_L01_00441588(s32, u128, s32, s32, u32, u32, f32, f32, f32);

/* Fires a shot from a given position along a given direction with damage from pvars +0x28B, then
   sets up the shot and its beam effect. */
void func_L01_0045AC80(u8 *moby, u128 position, u128 direction) {
    u8 *pvars = *(u8 **)(moby + 0xAC);
    u128 pos = position;
    u128 dir = direction;
    s32 mask = 0x80000000;
    s32 shot;

    shot = func_L01_004289F0(&pos, &dir, moby, 1, &mask, -1, 0xFFFFFFFF, 10.0f, (f32)pvars[0x28B]);
    if (shot != 0) {
        func_L01_00428BB0(shot, 4);
        func_L01_00428BF0(shot, 0x1E);
        func_L01_00441588(*(s32 *)(pvars + 0x5F0), pos, 0, -1, 0x84204080, 0x84204080, 0.5f, 1.0f, 1.25f);
    }
}
