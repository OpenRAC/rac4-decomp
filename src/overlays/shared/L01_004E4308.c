#include "common.h"

s32 func_L01_004E4358(void *object);
void func_00585D88(void *object);
void func_L01_00591BD8(void *object, s32 state, s32 arg);

/* Initializes a moby: stores the value of func_L01_004E4358 in two pvar bytes, then enters state
   1. */
void func_L01_004E4308(void *moby)
{
    u8 *vars = *(u8 **)((u8 *)moby + 0xAC);
    s32 value;

    value = func_L01_004E4358(moby);

    vars[0x76] = value;
    vars[0x75] = value;

    func_00585D88(moby);
    func_L01_00591BD8(moby, 1, -1);
}
