/* cflags: @divpad */
/* Decompiled by hdglifezach/openrac-deadlocked 2c4b3138 (decomp/matched). */
#include "common.h"

void func_0014F278(f32 *table, s16 offset, s16 start, f32 *work, f32 rate)
{
    f32 sum_in = 0.0f;
    f32 sum_out = 0.0f;
    f32 shift;
    s32 i;

    if (rate == 1.0f && offset == 0 && start == 0) {
        return;
    }
    for (i = 0; i < 65; i++) {
        if (i >= start) {
            s32 j = (s32)(i * rate) + offset;

            work[i] = table[j];
            if (j < 65) {
                work[i] = table[j];
            } else {
                work[i] = table[64];
            }
        } else {
            work[i] = table[i];
        }
        sum_in += table[i];
        sum_out += work[i];
    }
    shift = sum_in - sum_out;
    shift = shift / 65.0f;
    for (i = 0; i < 65; i++) {
        table[i] = work[i] + shift;
    }
}
