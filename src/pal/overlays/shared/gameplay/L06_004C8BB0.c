/* cflags: -O2 -G8 -Wuninitialized */
#include "common.h"
extern void func_00474368(void *, s32, s32);
extern void func_L06_004C8C28(void *, s32, s32);
extern void func_L06_004C8DF8(void *);
/* Initializes the vars, creates the rings for the target's mode and count, sets their scale and
   enters state 1. */
void func_L06_004C8BB0(void *moby)
{
    u8 *vars = *(u8 **)((u8 *)moby + 0xAC);
    *(u16 *)((u8 *)moby + 0x34) |= 1;
    *(s32 *)(vars + 0x54) = 1;
    *(f32 *)(vars + 0x50) = 1.0f;
    if (*(u8 *)(vars + 0xEC))
        *(u8 *)(vars + 0xED) = 0;
    func_L06_004C8C28(moby, *(u8 *)(vars + 0xEC), *(u8 *)(vars + 0xED));
    func_L06_004C8DF8(moby);
    func_00474368(moby, 1, -1);
}
