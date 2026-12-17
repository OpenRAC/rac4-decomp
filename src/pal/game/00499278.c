#include "common.h"

extern s32 D_003D8D50[];

s32 func_00499278(s32 buttons, s32 index)
{
    if ((u32)index >= 15) {
        return 0;
    }
    if (index == 0) {
        return buttons == 0;
    }
    return (buttons & D_003D8D50[index]) != 0;
}
