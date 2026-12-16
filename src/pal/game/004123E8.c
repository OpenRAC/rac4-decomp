/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"

extern s32 func_0040EAE0(s32, s32);
extern s32 func_0040EDE8__pal(s32, s32, s32);

/* Compares two numbers, stores the sign, and combines them larger first. */
s32 func_004123E8__pal(s32 a0, s32 a1, s32 *a2, s32 a3) {
    if (func_0040EAE0(a0, a1) >= 0) {
        *a2 = 1;
        return func_0040EDE8__pal(a0, a1, a3);
    }
    *a2 = -1;
    return func_0040EDE8__pal(a1, a0, a3);
}
