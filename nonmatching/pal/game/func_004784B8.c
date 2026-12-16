/* PAL SCES_532.85 near miss. BYTES 26/132 (19 words differ).
 * First differing words at +0x4, +0x8, +0xC, +0x10.
 * Review register allocation.
 * Reproduce with python3 tools/check_func.py --version pal func_004784B8 nonmatching/pal/game/func_004784B8.c --diff
 */
#include "vu0.h"
extern f32 func_00472EB8(f32, f32);
vu0_q func_004784B8(f32 r) {
    f32 x = func_00472EB8(-r, r);
    f32 y = func_00472EB8(-r, r);
    f32 z = func_00472EB8(-r, r);
    return vu0_pack(vu0_pair(vu0_bits(x), vu0_bits(y)), vu0_pair(vu0_bits(z), 0));
}
