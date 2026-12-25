#include "common.h"
s32 func_L01_00569918(void *, s32, s32); /* extern */

/* When the flag at +0x406 is set, calls func_L01_00569918 on the block at +0x2A0 with two
   colors. */
void func_L01_005698E0(void *squad) {
    if ((squad != NULL) && ((*(u8 *)((u8 *)(squad) + 0x406)) != 0)) {
        func_L01_00569918(squad + 0x2A0, 0x80000080, 0x80800060);
    }
}
