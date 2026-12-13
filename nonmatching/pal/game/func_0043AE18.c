/* cflags: -ffast-math */
/* PAL SCES_532.85 near miss. BYTES 4/180 (2 words differ).
 * First differing words at +0x7C, +0x80.
 * Review instruction order.
 * Reproduce with python3 tools/check_func.py --version pal func_0043AE18 nonmatching/pal/game/func_0043AE18.c --diff
 */
#include "vu0.h"

extern f32 func_00454370(f32, f32);
extern void func_00454328(f32, f32);

void func_0043AE18(u8 *arg0, f32 f0, f32 f1, f32 f2, f32 f3, f32 f4) {
    f32 scalar0;
    f32 scalar1;
    f32 scalar2;
    f32 scalar3;
    f32 scalar4;

    scalar0 = func_00454370(f1, f0);
    scalar1 = *(f32 *)(arg0);
    scalar2 = (scalar1 + ((f2 * scalar0) - (f3 * scalar1)));
    *(f32 *)(arg0) = scalar2;
    if ((f4 == 0.0f) == 0) {
        *(f32 *)(arg0) = (-(f4) > (f4 < scalar2 ? f4 : scalar2) ? -(f4) : (f4 < scalar2 ? f4 : scalar2));
    }
    scalar3 = __builtin_fabsf(scalar0);
    scalar4 = (-(scalar3) > (scalar3 < *(f32 *)(arg0) ? scalar3 : *(f32 *)(arg0))
                   ? -(scalar3)
                   : (scalar3 < *(f32 *)(arg0) ? scalar3 : *(f32 *)(arg0)));
    *(f32 *)(arg0) = scalar4;
    func_00454328(f0, scalar4);
}
