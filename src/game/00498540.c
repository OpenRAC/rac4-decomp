#include "common.h"

extern s32 D_003D8CF0[];

/* Tests the buttons against mask number index (of 15); number 0 stands for no button held. */
s32 func_00498540(s32 buttons, s32 index)
{
    if ((u32)index >= 15) {
        return 0;
    }
    if (index == 0) {
        return buttons == 0;
    }
    return (buttons & D_003D8CF0[index]) != 0;
}
