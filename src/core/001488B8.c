/* cflags: -O2 -G8 */
/* Decompiled by hdglifezach/openrac-deadlocked 2c4b3138 (decomp/matched). */
#include "common.h"

extern f32 *D_0016F81C[];

void func_001488B8(f32 *best, f32 step, f32 x, f32 end, s32 n, const f32 *w, f32 init, const s32 *k, f32 *bestx)
{
    f32 kk = 4096.0f;

    while (x <= end) {
        f32 acc = init;
        f32 cur = *best;
        s32 xi = (s32)(x * kk + 0.5f);
        f32 nx = x + step;
        s32 i;

        for (i = 0; i < n; i++) {
            acc += w[i] * D_0016F81C[0][(u32)(xi * k[i] + 0x800000) >> 24];
        }
        if (cur < acc) {
            *best = acc;
            *bestx = x;
        }
        x = nx;
    }
}
