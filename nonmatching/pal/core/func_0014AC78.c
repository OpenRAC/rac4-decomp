/* cflags: -fno-opt-stack */
/* Not matched: PAL SCES_532.85.
 * BYTES 11/348 (4 words differ).
 * In the fallback loop (*count < 4) the constant 7.0f and the accumulator swap $f1/$f2,
 * and the places/spec+7 pointer setups ($t0/$a0) come in the other order.
 * Reproduce: python3 tools/check_func.py --version pal func_0014AC78 nonmatching/pal/core/func_0014AC78.c --diff
 */
#include "common.h"

void func_00147D10(f32 *arg0, f32 *arg1, s32 arg2, f32 *arg3);
void func_0014A848(const f32 *values, s32 first, s32 end, s32 capacity, s32 *positions, s32 *count_out);
f32 func_0014AFA8(f32 *arg0, f32 fparg0, f32 fparg1, f32 fparg2);

/* Refines spectrum peaks into places[]/levels[]; falls back to 36 fixed places when fewer than 4. */
void func_0014AC78(f32 *arg0, f32 *arg1, f32 *spec, f32 *levels, f32 *places, s32 *count, s32 capacity)
{
    s32 peaks[100];
    s32 i;
    s32 p;
    f32 x;

    func_00147D10(arg0, arg1, 256, spec);
    func_0014A848(spec, 0, 256, capacity, peaks, count);
    for (i = 0; i < *count; i++) {
        p = peaks[i];
        places[i] = (f32)p + func_0014AFA8(&levels[i], spec[p - 1], spec[p], spec[p + 1]);
    }
    if (*count < 4) {
        x = 7.0f;
        for (p = 0; p < 36; p++) {
            places[p] = x;
            x += 7.0f;
            levels[p] = spec[(p + 1) * 7];
        }
        *count = 36;
    }
}
