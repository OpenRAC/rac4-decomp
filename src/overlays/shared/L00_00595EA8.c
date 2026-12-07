/* cflags: -mno-split-addresses */
#include "common.h"

extern f32 D_00222090[];

void func_L00_00595EA8(s32 n, s32 *out) {
    s32 i, j, best;
    f32 min;
    for (i = 0; i < n; i++) {
        best = -1;
        min = 1000000.0f;
        for (j = 0; j < n; j++) {
            f32 v = D_00222090[j];
            if (v < min) {
                min = v;
                best = j;
            }
        }
        out[i] = best;
        D_00222090[best] = 1000000.0f;
    }
}
