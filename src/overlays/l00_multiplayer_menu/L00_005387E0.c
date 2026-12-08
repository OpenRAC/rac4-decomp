/* cflags: @ee29 -O2 -G0 */
#include "common.h"

typedef struct Type1 {
    u64 *f0;
    s32 f4;
    s32 f8;
    s32 fC;
} Type1;

/* Signed compare of two numbers (sign flag at 0xC); a null one sorts first. */
s32 func_L00_005387E0(Type1 *arg0, Type1 *arg1) {
    s32 i;
    s32 gt;
    s32 lt;
    u64 t1;
    u64 t2;

    if (arg0 == 0 || arg1 == 0) {
        if (arg0 != 0) {
            return -1;
        } else if (arg1 != 0) {
            return 1;
        } else {
            return 0;
        }
    }
    if (arg0->fC != arg1->fC) {
        if (arg0->fC) {
            return -1;
        } else {
            return 1;
        }
    }
    if (arg0->fC == 0) {
        gt = 1;
        lt = -1;
    } else {
        gt = -1;
        lt = 1;
    }
    if (arg0->f4 > arg1->f4) {
        return gt;
    }
    if (arg0->f4 < arg1->f4) {
        return lt;
    }
    for (i = arg0->f4 - 1; i >= 0; i--) {
        t1 = arg0->f0[i];
        t2 = arg1->f0[i];
        if (t1 > t2) {
            return gt;
        }
        if (t1 < t2) {
            return lt;
        }
    }
    return 0;
}
