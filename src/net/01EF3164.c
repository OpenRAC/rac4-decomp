/* cflags: @ee296 -O2 -G0 -falign-jumps=1 -mno-split-addresses */
#include "common.h"

extern f64 func_0011EB70(s8 *a0);
extern s32 func_01EE3A18(void *arg0, const u8 *arg1);
extern s32 func_01EEE070(s32 arg0);

/* Looks up a value string, checks its first character, and stores it converted to a float through arg2. */
s32 func_01EF3164(void *arg0, const u8 *arg1, f32 *arg2) {
    s8 *p;

    p = (s8 *)func_01EE3A18(arg0, arg1);
    if (p != 0 && func_01EEE070(*p) != 0) {
        *arg2 = func_0011EB70(p);
        return 1;
    }
    return 0;
}
