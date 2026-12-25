#include "common.h"

/* Maps a value to another: 0 to 0, 1 and 5 to 1, 2 to 2, 3 to 3, anything else to -1. */
s32 func_L01_0045C8D8(s32 state)
{
    switch (state) {
    case 0:
        return 0;
    case 1:
    case 5:
        return 1;
    case 2:
        return 2;
    case 3:
        return 3;
    case 4:
    default:
        return -1;
    }
}
