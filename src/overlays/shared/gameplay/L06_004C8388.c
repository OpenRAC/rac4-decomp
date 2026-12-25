#include "common.h"

extern s32 func_L06_004C7210(u8 *);
extern s32 D_00222614;

/* Returns 1 when the time limit has run out or the linked path mover has reached its end. */
s32 func_L06_004C8388(void *moby)
{
    u8 *vars = *(u8 **)((u8 *)moby + 0xAC);
    if (*(s16 *)(vars + 0x8C) != -1 && *(s16 *)(vars + 0x8E) == 0)
        return 1;
    return func_L06_004C7210((u8 *)(D_00222614 + (*(s32 *)(vars + 0x6C) << 8))) != 0;
}
