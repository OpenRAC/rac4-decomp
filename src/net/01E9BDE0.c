/* cflags: @ee296 -O2 -G0 -mno-split-addresses */
#include "common.h"

extern s32 func_01E9B788(void *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4);
extern s32 func_01E9B890(void *arg0, u8 *arg1, s32 arg2, s32 arg3, s32 arg4);

/* Stores arg3 as the count word, runs the two stream calls and returns the count word, or -0x21E on failure. */
s32 func_01E9BDE0(void *arg0, s32 *arg1, u8 *arg2, s32 arg3) {
    s32 r;
    s32 n;
    *arg1 = arg3;
    if (func_01E9B788(arg0, 8, (s32)arg1, 4, arg3 * 4 + 4) < 0) {
        return -0x21E;
    }
    n = *arg1;
    if (n < 0) {
        return n;
    }
    r = func_01E9B890(arg0, arg2, (s32)arg1, 1, n * 4);
    if (r >= 0) {
        r = *arg1;
    }
    return r;
}
