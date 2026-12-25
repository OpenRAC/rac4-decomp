#include "common.h"
s32 func_L01_004EF8F8(s32);                     /* extern */

/* Deletes the walker base held in the private data, if any, and clears the link. */
void func_L01_004FB940(void *moby) {
    s32 walker;
    void *vars;

    vars = (*(void **)((u8 *)(moby) + 0xAC));
    walker = (*(s32 *)((u8 *)(vars) + 0x228));
    if (walker != 0) {
        func_L01_004EF8F8(walker);
        (*(s32 *)((u8 *)(vars) + 0x228)) = 0;
    }
}
