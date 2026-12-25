#include "common.h"
void func_L00_005F15B8();                        /* extern */

/* Calls a shared routine, clears byte 0x97 of the private data and returns 1. */
s32 func_L01_004FB6F0(s32 arg0, void *vars) {
    func_L00_005F15B8();
    (*(s8 *)((u8 *)(vars) + 0x97)) = 0;
    return 1;
}
