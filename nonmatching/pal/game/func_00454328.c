/* cflags: @ee29 -O2 -G0 */
/* Not matching yet. SIZE ours 68 / disc 72.
 * Reproduce with
 * python tools/check_func.py --version pal func_00454328 nonmatching/pal/game/func_00454328.c --diff
 */
#include "common.h"

f32 func_00454328(f32 a, f32 b)
{
    const f32 pi = 3.1415927f;
    f32 angle = a + b;

    if (!(angle < pi)) {
        return (angle - pi) - pi;
    }
    if (angle < -pi) {
        return (angle + pi) + pi;
    }
    return angle;
}
