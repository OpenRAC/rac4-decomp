/* cflags: @ee29 -O2 -G0 */
#include "common.h"

typedef struct Type1 {
    u64 *f0;
    s32 f4;
} Type1;

/* Compares two numbers word by word from the top; returns <0, 0 or >0. */
s32 func_L00_00538770(Type1 *arg0, Type1 *arg1) {
    s32 i;
    u64 *ap;
    u64 *bp;
    u64 t1;
    u64 t2;

    i = arg0->f4 - arg1->f4;
    if (i != 0) {
        return i;
    }
    ap = arg0->f0;
    bp = arg1->f0;
    for (i = arg0->f4 - 1; i >= 0; i--) {
        t1 = ap[i];
        t2 = bp[i];
        if (t1 != t2) {
            return (t1 > t2) ? 1 : -1;
        }
    }
    return 0;
}
