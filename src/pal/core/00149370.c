/* cflags: -fno-opt-stack */
#include "common.h"

f32 func_00135770(f32);
void func_0014A848(const f32 *values, s32 first, s32 end, s32 capacity, s32 *positions, s32 *count_out);
void func_00149570(f32 *arg0, s32 arg1, f32 *arg2, s32 arg3);
void func_0014A6C8(f32 *, s32, f32 *, f32 *, f32 *);
void func_0014ADD8(f32 *arg0, f32 *arg1, u32 arg2, f32 fparg0);
void func_001496F8__pal(f32 *, s32, f32 *, s32);

// Keeps the found peaks below arg1 that pass the envelope and level thresholds, then ends the list with 0x7FFF.
void func_00149370__pal(f32 *arg0, s32 arg1, s32 *arg2, s32 *arg3, f32 arg4) {
    f32 coef[8];
    f32 autoc[8];
    f32 refl[8];
    f32 env[88];
    f32 err;
    s32 order;
    s32 count;
    s32 i;

    func_0014A848(arg0, 0, 0x57, 0x2B, arg2, arg3);
    order = func_00135770((f32)arg1 * 5.0f / 86.0f);
    if (order > 7) {
        order = 7;
    }
    func_00149570(arg0, arg1, autoc, order);
    autoc[0] *= 1.0000009536743164f;
    func_0014A6C8(autoc, order, coef, refl, &err);
    func_0014ADD8(coef, coef, order, 0.98f);
    func_001496F8__pal(coef, order, env, arg1);
    err *= 0.2f;
    arg4 *= 0.00065536f;
    count = 0;
    for (i = 0; i < *arg3; i++) {
        s32 k = arg2[i];

        if (k < arg1 && err <= arg0[k] * env[k] && arg4 < arg0[k]) {
            arg2[count] = k;
            count++;
        }
    }
    arg2[count] = 0x7FFF;
    arg2[count + 1] = 0x7FFF;
    arg2[count + 2] = 0x7FFF;
    arg2[count + 3] = 0x7FFF;
    *arg3 = count;
}
