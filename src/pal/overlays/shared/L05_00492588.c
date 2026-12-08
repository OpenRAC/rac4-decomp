#include "common.h"

typedef int u128 __attribute__((mode(TI)));

extern u8 *func_L05_00488978(u128);
extern void func_L05_00492990(u8 *);
extern void func_00474368(u8 *, s32, s32);

/* Link up to vars+0x240 objects returned by func_L05_00488978 into the list at vars+0x244, then reset the stored positions to the moby position. */
s32 func_L05_00492588(u8 *moby)
{
    u8 *vars = *(u8 **)(moby + 0xAC);
    u8 *member;
    u8 *mvars;
    s32 i;
    u128 pos;

    *(u8 **)(vars + 0x244) = 0;
    for (i = 0; i < *(s32 *)(vars + 0x240); i++) {
        member = func_L05_00488978(*(u128 *)(moby + 0x10));
        if (member != 0) {
            mvars = *(u8 **)(member + 0xAC);
            *(u8 **)(mvars + 0x2A0) = moby;
            *(u8 **)(mvars + 0x2A4) = *(u8 **)(vars + 0x244);
            *(u8 **)(vars + 0x244) = member;
        } else {
            break;
        }
    }
    *(s16 *)(vars + 0x26C) = -1;
    *(f32 *)(vars + 0x258) = 1.0f;
    pos = *(u128 *)(moby + 0x10);
    *(u128 *)(vars + 0x1E0) = pos;
    *(u128 *)(vars + 0x220) = pos;
    *(u128 *)(vars + 0x230) = pos;
    *(u128 *)(vars + 0x210) = pos;
    *(u128 *)(vars + 0x200) = pos;
    *(u128 *)(vars + 0x1F0) = pos;
    func_L05_00492990(moby);
    *(f32 *)(vars + 0x258) = 1.0f;
    func_00474368(moby, 1, 0);
    return 1;
}
