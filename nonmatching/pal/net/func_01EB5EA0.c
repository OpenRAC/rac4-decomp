/* cflags: @ee296 -O3 -G0 */
/*
 * PAL near match. Stock verdict: BYTES 1/268 (1 words differ).
 * Positional PAL relocation audit: 4/7 references agree in both carriers.
 * The other three address pairs agree after supplying the following PAL bindings in memory:
 * D_00169508 -> 0x00169588, D_001B26C0 -> 0x001B2740, D_001B2700 -> 0x001B2780.
 * Address operands corroborated by the PAL body of 01EB5EA0 and the sibling 01EB5E08 in main
 * and frontbin.
 * The last difference is a likely versus ordinary signed length branch at +0x9C.
 * This path requires a nonnegative output capacity backed by capacity times eight bytes and an
 * RPC result capped by the requested three records. The stack sample buffer has room for three
 * 16-byte entries.
 * Canonical data identities have three PAL address bindings missing from the checked-in table.
 * See the independently corroborated bindings above.
 * Additional whole-file optimization, scheduling, EE29 and EE32 profile checks did not improve the retained branch difference.
 * From the clone root:
 * python tools/check_func.py --version pal func_01EB5EA0__pal nonmatching/pal/net/func_01EB5EA0.c --diff
 */
#include "common.h"

extern s32 D_00169508;
extern char D_001B26C0[];
extern s32 D_001B2700[];
extern void *func_0011A518(void *, s32, u32);
extern s32 func_01E9BF20(void *, s32 *, s32, s32);
extern s32 func_01EB4D80(u8 *);

s32 func_01EB5EA0__pal(s32 *arg0, s32 arg1, s32 *arg2) {
    u8 buf[0x30];
    s32 n;
    s32 i;

    if (D_00169508 < 0) {
        return 0xC350;
    }
    if (arg0 == 0) {
        return 2;
    }
    if (arg2 == 0) {
        return 2;
    }
    func_0011A518(buf, 0, 0x30);
    func_0011A518(arg0, 0, (u32)arg1 * 8);
    *arg2 = 0;
    n = func_01E9BF20(D_001B26C0, D_001B2700, (s32)(u32)buf, 3);
    if (n < 0) {
        return 0xC350;
    }
    i = 0;
    while (i < arg1 && i < n) {
        arg0[i * 2] = func_01EB4D80(buf + i * 16);
        i++;
        (*arg2)++;
    }
    return 0;
}
