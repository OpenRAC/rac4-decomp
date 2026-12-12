#include "common.h"

extern short D_0023F2A8[];
extern s32 D_00222010;
extern s32 func_004FE948(s32 *, s32, s32, s32);

u32 func_0045E748(void)
{
    return func_004FE948(&D_00222010, D_0023F2A8[0] + 1, 0, 0xF);
}
