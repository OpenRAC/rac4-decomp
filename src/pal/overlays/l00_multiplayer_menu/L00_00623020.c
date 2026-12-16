#include "common.h"

extern s32 D_003D8CF0[];

s32 func_L00_00623020(s32 buttons, s32 index)
{
    if ((u32)index >= 15) {
        return 0;
    }
    if (index == 0) {
        return buttons == 0;
    }
    return (buttons & D_003D8CF0[index]) != 0;
}
