#include "common.h"
s32 func_L00_005F1778(s32, void *, s32);    /* extern */

/* Stores the point of the vars' tracked moby at offset 0x30, if there is one. */
void func_L01_0050F848(s32 arg0, void *vars) {
    s32 tracked;

    tracked = (*(s32 *)((u8 *)(vars) + 0x10));
    if (tracked != 0) {
        func_L00_005F1778(tracked, vars + 0x30, 0);
    }
}
