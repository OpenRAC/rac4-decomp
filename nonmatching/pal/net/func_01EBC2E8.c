/* cflags: @ee296 -O2 -G0 */
/* PAL SCES_532.85 near miss. BYTES 1/364 (1 words differ).
 * First differing word at +0x44.
 * The rank loop assumes a valid peer table and three signed byte ranks.
 * Reproduce with python3 tools/check_func.py --version pal func_01EBC2E8__pal nonmatching/pal/net/func_01EBC2E8.c --diff
 */
#include "common.h"

typedef struct {
    char _p0[0x19C];
    u16 f19C;
} Type0;

typedef struct {
    u32 *f0;
    u32 f4[3];
    u32 f10;
} Type1;

extern s32 func_01EBBE48(Type0 *arg0, u32 arg1, u16 arg2, s8 **arg3);

s32 func_01EBC2E8__pal(Type0 *arg0, Type1 *arg1, u16 arg2, u32 unused) {

    u16 sel = 0xFFFE;
    s8 *res = NULL;
    u32 i;
    u32 n;
    s8 m;
    s32 r;

    for (i = 0, n = 0; i < arg0->f19C; i++) {
        if (arg1->f0[i] == 0) {
            continue;
        }
        if (arg2 == i) {
            sel = n;
            break;
        }
        n++;
    }

    r = func_01EBBE48(arg0, arg1->f10, sel, &res);
    if (r != 0) {
        return r;
    }

    for (n = 0; n < 3; n++) {
        if (res[n] == -1) {
            arg1->f4[n] = 0;
        } else {
            m = 0;
            for (i = 0; i < arg0->f19C; i++) {
                if (arg1->f0[i] == 0) {
                    continue;
                }
                if (m == res[n]) {
                    arg1->f4[n] = arg1->f0[i];
                    break;
                }
                m++;
            }
        }
    }
    return 0;
}
