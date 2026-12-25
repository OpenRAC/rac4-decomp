/* cflags: -fno-opt-stack */
#include "common.h"

/* Spreads two arrays backwards in place: entries from the top down to limit are repeated factor times,
   lower entries are copied once and followed by factor - 1 zeros. */
void func_001504B0__pal(s32 dst, s32 src, s32 factor, f32 *x, f32 *y, s32 limit) {
    s32 k;

    dst--;
    for (src--; src >= limit; src--) {
        for (k = 0; k < factor; k++, dst--) {
            y[dst] = y[src];
            x[dst] = x[src];
        }
    }
    for (; src >= 0; src--) {
        y[dst] = y[src];
        x[dst] = x[src];
        dst--;
        for (k = 1; k < factor; k++, dst--) {
            y[dst] = 0.0f;
            x[dst] = 0.0f;
        }
    }
}
