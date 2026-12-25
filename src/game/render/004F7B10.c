#include "common.h"

extern void func_004F7420(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5);

/* Calls func_004F7420 for a 64x64 size. */
void func_004F7B10(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    func_004F7420(arg0, arg1, arg2, 0x40, 0x40, arg3);
}
