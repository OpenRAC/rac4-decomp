/* PAL SCES_532.85 near miss. BYTES 23/124 (17 words differ).
 * First differing words at +0x4, +0x8, +0xC, +0x10.
 * Review register allocation.
 * Reproduce with python3 tools/check_func.py --version pal func_004785C0 nonmatching/pal/game/func_004785C0.c --diff
 */
#include "vu0.h"

extern f32 func_00472EB8(f32, f32);

vu0_q func_004785C0(f32 f0, f32 f1) {
    f32 scalar0;
    f32 scalar1;
    f32 scalar2;

    scalar0 = func_00472EB8(f0, f1);
    scalar1 = func_00472EB8(f0, f1);
    scalar2 = func_00472EB8(f0, f1);
    return vu0_pack(vu0_pair(vu0_bits(scalar0), vu0_bits(scalar1)), vu0_pair(vu0_bits(scalar2), 0));
}
