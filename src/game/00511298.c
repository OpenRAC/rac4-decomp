#include "common.h"

extern s32 func_005112C8(s32);

/* The word func_005112C8 returns a pointer to, or 0xFFFFFFFF when it returns null. */
u32 func_00511298(s32 arg0) {
    u32 *p = (u32 *)func_005112C8(arg0);
    if (p != 0) {
        return *p;
    }
    return 0xFFFFFFFF;
}
