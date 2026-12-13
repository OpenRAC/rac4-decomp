/* cflags: -mvu0-use-vf0-vf2 */
/* PAL SCES_532.85 near miss. BYTES 37/216 (21 words differ).
 * First differing words at +0x4C, +0x50, +0x54, +0x5C.
 * Review the remaining code generation differences.
 * Reproduce with python3 tools/check_func.py --version pal func_L05_004D8218 nonmatching/pal/l05_dark_cathedral/func_L05_004D8218.c --diff
 */
#include "vu0.h"
extern f32 func_00454140(f32);
extern f32 func_00454158(f32);
extern f32 D_L05_003ADEB8[][2];
void func_L05_004D8218(vu0_q *base, vu0_q *out, f32 scale, f32 angle) {
    f32 c = func_00454140(angle);
    f32 s = func_00454158(angle);
    s32 i;
    for (i = 0; i < 4; i++) {
        f32 x = D_L05_003ADEB8[i][0];
        f32 y = D_L05_003ADEB8[i][1];
        f32 dx = (x * c - y * s) * scale;
        f32 dy = (y * c + x * s) * scale;
        out[i] = base[2];
        out[i] = vu0_add_x(out[i], vu0_from_float(dx));
        out[i] = vu0_add_y(out[i], vu0_from_float(dy));
    }
}
