/* cflags: @ee296 -O2 -G0 -fno-strict-aliasing */
#include "common.h"

typedef struct {
    s32 f0;
    s32 f4;
    u64 *f8;
} Type1;

/* Subtracts a u64 from a bignum in place, propagating the borrow; 0x109 on underflow. */
s32 func_0040F000__pal(u64 value, Type1 *num) {
    u64 *d = num->f8;
    s32 last;
    s32 i;

    if (d[0] >= value) {
        d[0] -= value;
        return 0;
    }
    d[0] -= value;
    last = num->f4 - 1;
    for (i = 1; i <= last; i++) {
        if (--d[i] != (u64)-1) {
            break;
        }
    }
    if (i < last) {
        return 0;
    }
    if (i > last) {
        return 0x109;
    }
    if (d[i] == 0) {
        num->f4--;
    }
    return 0;
}
