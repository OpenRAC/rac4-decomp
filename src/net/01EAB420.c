/* cflags: @ee296 -O2 -G0 */
#include "common.h"

typedef struct {
    u32 f0;
    u32 f4;
} Type1;

/* Computes the non-negative difference (arg1 - arg0) of two (seconds, microseconds) timestamps. */
s32 func_01EAB420(Type1 *arg0, Type1 *arg1, Type1 *arg2) {
    if (arg0 == 0) {
        return 2;
    }
    if (arg1 == 0) {
        return 2;
    }
    if (arg2 == 0) {
        return 2;
    }
    if (arg0->f0 == arg1->f0) {
        if (arg0->f4 > arg1->f4) {
            arg2->f0 = 0;
            arg2->f4 = 0;
            return 0;
        }
        arg2->f0 = 0;
        arg2->f4 = arg1->f4 - arg0->f4;
    } else if (arg0->f0 < arg1->f0) {
        if (arg1->f4 < arg0->f4) {
            arg2->f0 = arg1->f0 - arg0->f0 - 1;
            arg2->f4 = 1000000 - (arg0->f4 - arg1->f4);
        } else {
            arg2->f0 = arg1->f0 - arg0->f0;
            arg2->f4 = arg1->f4 - arg0->f4;
        }
    } else {
        arg2->f0 = 0;
        arg2->f4 = 0;
        return 0;
    }
    return 0;
}
