/* cflags: -G0 -fno-opt-stack */
#include "common.h"

extern f32 *D_0016F89C;
extern void func_00147D88(f32 *arg0, s32 arg1, s32 *arg2, f32 *arg3);
extern f32 func_00147DE0(f32 value);

/* Adjust bins 1 through 63 using a five-point envelope, then restore the peak level. */
void func_00147E48__pal(f32 *arg0, f32 *arg1, f32 arg2)
{
    f32 env[5];
    s32 idx;
    f32 peak;
    s32 idx2;
    f32 peak2;
    f32 prod;
    f32 base;
    f32 sq;
    f32 lin;
    f32 delta;
    f32 lo;
    f32 fraction;
    f32 interp;
    s32 i;
    s32 j;
    s32 k;

    func_00147D88(arg0, 0x40, &idx, &peak);
    prod = 1.0f;
    for (i = 0; i < 11; i++) {
        prod *= 1.0f - arg1[i + 1] * arg1[i + 1];
    }
    base = arg2 - func_00147DE0(prod) * 0.5f;
    sq = arg1[0] * arg1[0] + 1.0f;
    lin = arg1[0] * -2.0f;
    for (i = 0, j = 0; i < 5; j += 32, i++) {
        env[i] = base - func_00147DE0(sq + lin * D_0016F89C[j]) * 0.5f;
    }
    for (k = 1; k < 0x40; k++) {
        fraction = (k & 15) * 0.0625f;
        lo = env[k >> 4];
        interp = lo + fraction * (env[(k >> 4) + 1] - lo);
        delta = (arg0[k] - interp) * 0.5f;
        if (delta > 0.2630344033241272f) {
            delta = 0.2630344033241272f;
        }
        delta = (delta > -1.0f) ? delta : -1.0f;
        if (k < 16) {
            delta *= k * 0.0625f;
        }
        arg0[k] = arg0[k] + delta;
    }
    func_00147D88(arg0, 0x40, &idx2, &peak2);
    delta = peak - peak2;
    for (k = 0; k < 0x40; k++) {
        arg0[k] += delta;
    }
}
