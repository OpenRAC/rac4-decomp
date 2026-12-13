/* PAL SCES_532.85 near miss. SIZE ours 168 / disc 164. BYTES 28/168 including the unmatched tail.
 * First differing words at +0x80, +0x84, +0x88, +0x8C.
 * Review the data layout.
 * Reproduce with python3 tools/check_func.py --version pal func_004F60A8 nonmatching/pal/game/func_004F60A8.c --diff
 */
#include "common.h"
extern f32 D_00220A10;

void func_004F60A8(s32 t, s32 end, s32 in, s32 out)
{
    --end;
    if (t <= 0 || t >= end)
        D_00220A10 = 0.0f;
    else if (t <= in)
        D_00220A10 = (f32)t / in;
    else if (t > end - out)
        D_00220A10 = (f32)(end - t) / out;
    else
        D_00220A10 = 1.0f;
    D_00220A10 = 1.0f - D_00220A10;
}
