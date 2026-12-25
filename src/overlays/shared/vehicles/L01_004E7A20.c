#include "common.h"
s32 func_L01_004EF8F8(s32);                         /* extern */

/* Releases the moby attached at pvars+0x2F4, if any, and clears the link. */
void func_L01_004E7A20(void *moby) {
    s32 attached;
    void *vars;

    vars = (*(void **)((u8 *)(moby) + 0xAC));
    attached = (*(s32 *)((u8 *)(vars) + 0x2F4));
    if (attached != 0) {
        func_L01_004EF8F8(attached);
        (*(s32 *)((u8 *)(vars) + 0x2F4)) = 0;
    }
}
