/* Decompiled by hdglifezach/openrac-deadlocked 2c4b3138 (decomp/matched). */
#include "common.h"

void func_00147D88(f32 *a, s32 n, s32 *idx, f32 *val) {
    f32 max = *a++;
    s32 best = 0;
    s32 i;
    f32 v;
    for (i = 1; i < n; i++) {
        v = *a++;
        if (max < v) {
            max = v;
            best = i;
        }
    }
    *idx = best;
    *val = max;
}
