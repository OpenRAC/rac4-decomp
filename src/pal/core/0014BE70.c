/* cflags: -fno-opt-stack */
#include "common.h"

extern const f32 D_001A0198[];
extern void func_00147D88(f32 *arg0, s32 arg1, s32 *arg2, f32 *arg3);

/* Checks the 2x/3x harmonic bins of the last peak; if quiet, re-picks a lone peak or drops it. */
void func_0014BE70__pal(f32 *arg0, s32 *arg1, s32 *arg2, s32 *arg3) {
    s32 count;
    s32 i;
    s32 last;
    s32 found;
    f32 base;
    f32 limit;
    f32 target;
    s32 idx;
    f32 val;

    count = *arg2;
    i = arg1[count - 1];
    base = D_001A0198[i];
    last = *arg3;
    if (base <= 30.0f) {
        limit = arg0[i] * 0.2f;
        found = 0;
        target = base * 2.0f;
        do {
            i++;
        } while (D_001A0198[i] < target);
        if (arg0[i - 1] < limit && arg0[i] < limit) {
            found = 1;
        }
        target = base * 3.0f;
        do {
            i++;
        } while (D_001A0198[i] < target);
        if (arg0[i - 1] < limit && arg0[i] < limit) {
            found = 1;
        }
        if (found == 1) {
            if (count == 1) {
                func_00147D88(&arg0[i], 0x4A - i, &idx, &val);
                *arg1 = idx + i;
            } else {
                count--;
                if (last == count) {
                    last = 0;
                }
            }
        }
    }
    *arg3 = last;
    *arg2 = count;
}
