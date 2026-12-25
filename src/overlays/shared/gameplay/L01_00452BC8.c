#include "common.h"
s32 func_L01_00452698();                        /* extern */

/* Switches the barrier off, setting it up first if it has not run yet. */
void func_L01_00452BC8(void *moby) {
    void *vars;

    vars = (*(void **)((u8 *)(moby) + 0xAC));
    if ((*(u8 *)((u8 *)(moby) + 0x20)) == 0) {
        func_L01_00452698();
    }
    (*(s8 *)((u8 *)(vars) + 0x12)) = 0;
}
