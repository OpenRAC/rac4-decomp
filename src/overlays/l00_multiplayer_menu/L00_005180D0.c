#include "common.h"

extern s32 func_0051ECA0(void *, s32, s32 *, u32, s32, s32, s32);

// Forwards the field at 0x1C of arg0, arg3, arg4, -1, arg1, arg2 and 0 to func_0051ECA0.
s32 func_L00_005180D0(u8 *arg0, s32 arg1, s32 arg2, s32 arg3, s32 *arg4) {
    return func_0051ECA0(*(void **)(arg0 + 0x1C), arg3, arg4, 0xFFFFFFFF, arg1, arg2, 0);
}
