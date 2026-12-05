/* Not matching yet: BYTES 9/364 (tools/try_func.py func_01EBC2E8 --diff). Not part of the build. */
/* cflags: @ee296 -O2 -G0 */
#include "common.h"

typedef struct {
    char _p0[0x19C];
    u16 f19C;
} Type0;

typedef struct {
    u32 *f0;
    u32 f4[3];
    void *f10;
} Type1;

extern s32 func_01EBBE48(Type0 *arg0, void *arg1, u16 arg2, s32 *arg3);

s32 func_01EBC2E8(Type0 *arg0, Type1 *arg1, u32 arg2) {
    u32 t = arg2 & 0xFFFF;
    u16 sel = 0xFFFE;
    s8 *res = NULL;
    u32 i;
    u32 n;
    u32 k;
    s8 m;
    s32 r;

    for (i = 0, n = 0; i < arg0->f19C; i++) {
        if (arg1->f0[i] == 0) {
            continue;
        }
        if (t == i) {
            sel = n;
            break;
        }
        n++;
    }

    r = func_01EBBE48(arg0, arg1->f10, sel, (s32 *)&res);
    if (r != 0) {
        return r;
    }

    for (k = 0; k < 3; k++) {
        if (res[k] == -1) {
            arg1->f4[k] = 0;
        } else {
            m = 0;
            for (i = 0; i < arg0->f19C; i++) {
                if (arg1->f0[i] == 0) {
                    continue;
                }
                if (m == res[k]) {
                    arg1->f4[k] = arg1->f0[i];
                    break;
                }
                m++;
            }
        }
    }
    return 0;
}
