#include "common.h"
extern u8 *D_00222990;
/* Tests the word at +0x108 of the state of the moby's scene slot; when it is set, clears it and
   returns 1, else returns 0. */
s32 func_L01_005241A0(u8 *moby)
{
    u8 *state = *(u8 **)(D_00222990 + *(s16 *)(moby + 0x84) * 32 + 0x1C);
    if (*(s32 *)(state + 0x108) != 0) {
        *(s32 *)(state + 0x108) = 0;
        return 1;
    }
    return 0;
}
