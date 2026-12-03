/* PAL SCES_532.85 near miss. BYTES 16/272 (5 words differ) in all 14 placements.
 * The remaining instructions differ in conversion and division scheduling and one temporary register.
 * Reproduce with python tools/check_func.py --version pal func_L00_006997B0 nonmatching/pal/shared/func_L00_006997B0.c --diff
 */
#include "common.h"

extern f32 func_004756D0(f32, f32, f32);

/* Ease between adjacent samples of a curve with a positive period. */
f32 func_L00_006997B0(s32 unused, f32 position, s32 period, f32 (*sample)(s32)) {
    f32 scaled = position * period;
    s32 whole = (s32)scaled;
    f32 fraction = scaled - whole;
    s32 index = whole % period;
    s32 next;
    f32 first, second;

    if (position < 0.0f) {
        s32 last = period - 1;
        index = (index + last + period) % period;
        fraction += 1.0f;
    }
    next = (index + 1) % period;

    if (fraction < 0.5f) {
        f32 lower = fraction + fraction;
        fraction = lower * lower * 0.5f;
    } else {
        f32 upper = fraction - 0.5f;
        f32 one = 1.0f;
        upper = upper + upper;
        upper = one - upper;
        fraction = one - upper * upper * 0.5f;
    }

    first = sample(period * index);
    second = sample(period * next);
    return func_004756D0(first, second, fraction);
}
