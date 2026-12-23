/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"

extern s32 func_01E9B838(s32, s32 *, s32, s32, s32);
extern s32 func_01E9B788(s32, s32, s32 *, s32, s32);

/* Sends a request then reads a 4-byte reply; returns the reply, or an error code. */
s32 func_01E9BA68__pal(s32 a0, s32 *a1, s32 a2) {
    s32 r = func_01E9B838(a0, a1, 1, a2, 0x40);
    s32 v;

    if (r < 0) {
        return r;
    }
    if (func_01E9B788(a0, 1, a1, 0x44, 4) < 0) {
        return -0x21E;
    }
    v = *a1;
    return v != 0 ? v : -0x21C;
}
