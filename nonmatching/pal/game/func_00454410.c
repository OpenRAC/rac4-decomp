/* Not matching yet. BYTES 26/56 (10 words differ).
 * Differing instruction offsets include 0x0, 0xC, 0x10, 0x14 and later offsets.
 * Reproduce with
 * python tools/check_func.py --version pal func_00454410 nonmatching/pal/game/func_00454410.c --diff
 */
#include "common.h"

f32 func_00454410(f32 a, f32 b)
{
    const f32 pi = 3.1415927f;
    f32 distance = __builtin_fabsf(a - b);

    if (distance < pi) {
        return distance;
    }
    return (pi - distance) + pi;
}
