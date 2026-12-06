/* cflags: @ee29 -O2 -G0 -fno-strict-aliasing */
#include "common.h"

extern u64 func_0012FE48(u64, u64);
extern s64 func_L00_0053BCF0(s64, s64, s64);

/* divide a multi-word number in place by a divisor, top word first; returns the remainder and trims a zero top word */
u64 func_L00_005390E0(s32 *arg0, u64 arg1) {
    s32 n;
    s32 i;
    u64 r;
    u64 w;
    u64 q;

    n = arg0[1];
    if (n == 0) {
        return 0;
    }
    r = 0;
    for (i = n - 1; i >= 0; i--) {
        w = ((u64 *)arg0[0])[i];
        q = func_L00_0053BCF0(r, w, arg1);
        r = w - func_0012FE48(q, arg1);
        ((u64 *)arg0[0])[i] = q;
    }
    n = arg0[1];
    if (n > 0 && ((u64 *)arg0[0])[n - 1] == 0) {
        arg0[1] = n - 1;
    }
    return r;
}
