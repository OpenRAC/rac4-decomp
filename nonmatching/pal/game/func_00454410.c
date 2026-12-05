/* cflags: @ee29-01 -O2 -G0 -Wa,-G0 */
/* PAL SCES_532.85 near miss. BYTES 26/56 (10 words differ).
 * The retail upper branch doubles pi before subtracting the angle distance.
 * The stock compiler folds that sum and still schedules the absolute-value test differently.
 * Reproduce with
 * python tools/check_func.py --version pal func_00454410 nonmatching/pal/game/func_00454410.c --diff
 */
#include "common.h"

f32 func_00454410(f32 a, f32 b)
{
    const f32 pi = 3.1415927f;
    f32 distance = __builtin_fabsf(a - b);

    if (!(distance < pi)) {
        distance = (pi + pi) - distance;
    }
    return distance;
}
