/* PAL SCES_532.85 near miss. BYTES 16/140 (7 words differ).
 * First differing words at +0x1C, +0x20, +0x34, +0x3C.
 * Review compiler profile and instruction selection.
 * Reproduce with python3 tools/check_func.py --version pal func_L00_0077FD30 nonmatching/pal/l00_multiplayer_menu/func_L00_0077FD30.c --diff
 */
#include "common.h"
extern f32 D_00173834[], D_00173838[];
extern f32 D_00173830[];
extern f32 func_L00_0077FCA0(f32, f32, f32);

f32 func_L00_0077FD30(s32 a, s32 b, f32 x, f32 y) {
    f32 lo, hi;
    a -= b;
    if (a) {
        x = y - x;
        y = 1.0f;
        if (a < 0) y = -1.0f;
        x *= y;
        x += D_00173830[0];
        x /= D_00173830[0];
        hi = D_00173838[0];
        lo = D_00173834[0];
    } else {
        x = y - x;
        x /= D_00173830[0];
        lo = -1.0f;
        hi = 1.0f;
    }
    return func_L00_0077FCA0(x, lo, hi);
}
