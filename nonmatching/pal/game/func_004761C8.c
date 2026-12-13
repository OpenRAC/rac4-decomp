/* PAL SCES_532.85 near miss. BYTES 13/156 (6 words differ).
 * First differing words at +0x3C, +0x48, +0x4C, +0x50.
 * Review instruction order.
 * Reproduce with python3 tools/check_func.py --version pal func_004761C8 nonmatching/pal/game/func_004761C8.c --diff
 */
#include "common.h"
extern f32 func_00476020(f32 *, f32, f32, f32, f32);
f32 func_004761C8(f32 *x, f32 *v, f32 target, f32 a, f32 b, f32 c) {
    f32 delta;
    func_00476020(v, target - *x, a, b, c);
    delta = *x + *v;
    *x = delta;
    delta = target - delta;
    if (__builtin_fabsf(delta) < c * 0.01f) {
        *x = target;
        *v = 0.0f;
        return *v;
    }
    return delta;
}
