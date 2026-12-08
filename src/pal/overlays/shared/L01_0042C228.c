#include "common.h"

typedef int u128 __attribute__((mode(TI)));

extern s16 func_0054BD48(u8 *a0, s32 a1);
extern void *func_00548D28(s32 arg0, s32 arg1);
extern s32 func_0054BCF0(const u8 *inventory, s32 slot, s32 kind);
extern int func_00474BB0(void *, float, u128, int, float, float, int, int, int);
extern f32 D_00220A40;

// Builds effect flags from the state and count of inventory item 9, then calls func_00474BB0 on the moby.
void func_L01_0042C228(u8 *moby, u128 vec, f32 arg)
{
    u8 *vars = *(u8 **)(moby + 0xAC);
    s32 flags = 0x800;
    u8 level;
    s32 count;

    if (func_0054BD48(*(u8 **)(*(u8 **)(vars + 0xB0) + 0x26E4), 9) == 3) {
        flags |= 0x800000;
    }
    if (func_0054BD48(*(u8 **)(*(u8 **)(vars + 0xB0) + 0x26E4), 9) == 7) {
        flags |= 0x80;
    }
    if (func_0054BD48(*(u8 **)(*(u8 **)(vars + 0xB0) + 0x26E4), 9) == 8) {
        flags |= 0x40;
    }
    if (func_0054BD48(*(u8 **)(*(u8 **)(vars + 0xB0) + 0x26E4), 9) == 6) {
        flags |= 0x100;
    }
    if (func_0054BD48(*(u8 **)(*(u8 **)(vars + 0xB0) + 0x26E4), 9) == 5) {
        flags |= 0x400;
    }
    level = ((u8 *)func_00548D28(9, 0))[0x2F];
    count = func_0054BCF0(*(u8 **)(*(u8 **)(vars + 0xB0) + 0x26E4), 9, 4);
    if (count > 0) {
        flags |= 0x20;
        level += count;
    }
    func_00474BB0(moby, 0.3f, vec, flags, arg, ((f32)count * D_00220A40 + 1.0f) * 0.5f, 1, level, 0);
}
