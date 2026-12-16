/* cflags: -fno-opt-stack */
#include "common.h"

void func_00147D10(f32 *arg0, f32 *arg1, s32 arg2, f32 *arg3);
void func_0014A848(const f32 *values, s32 first, s32 end, s32 capacity, s32 *positions, s32 *count_out);
f32 func_0014AFA8(f32 *arg0, f32 fparg0, f32 fparg1, f32 fparg2);

/* Refine spectrum peaks. With fewer than four peaks, sample 36 evenly spaced bins. */
void func_0014AC78__pal(f32 *arg0, f32 *arg1, f32 *spec, f32 *levels, f32 *places, s32 *count, s32 capacity)
{
    s32 peaks[100];
    s32 i;
    s32 p;
    f32 x;
    f32 step;
    f32 *dst;
    f32 *pos;
    u32 sample;

    func_00147D10(arg0, arg1, 256, spec);
    func_0014A848(spec, 0, 256, capacity, peaks, count);
    for (i = 0; i < *count; i++) {
        p = peaks[i];
        places[i] = (f32)p + func_0014AFA8(&levels[i], spec[p - 1], spec[p], spec[p + 1]);
    }
    if (*count < 4) {
        step = 7.0f;
        x = step;
        dst = levels;
        pos = places;
        sample = (u32)(spec + 7);
        for (p = 0; p < 36; p++) {
            *pos = x;
            x += step;
            ++pos;
            *dst++ = *(f32 *)sample;
            sample += 7 * sizeof(*spec);
        }
        *count = 36;
    }
}
