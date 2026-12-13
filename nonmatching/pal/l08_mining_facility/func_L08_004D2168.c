/* cflags: -O2 -G8 -fopt-stack -mvu0-use-vf0-vf2 -fno-schedule-insns */
/* PAL SCES_532.85 near miss. BYTES 27/212 (21 words differ).
 * First differing words at +0x10, +0x18, +0x2C, +0x40.
 * Review register allocation.
 * Reproduce with python3 tools/check_func.py --version pal func_L08_004D2168 nonmatching/pal/l08_mining_facility/func_L08_004D2168.c --diff
 */
#include "vu0.h"
extern f32 func_00454328(f32, f32);
void func_L08_004D2168(u8 *obj) {
    int i = 0;
    u8 **p = (u8 **)(*(u8 **)(obj + 0xAC) + 0x5C0);
    f32 step = 45.0f, radians = 0.0174532924f;
loop: {
    if (*p) {
        vu0_q delta = vu0_scalar(0x3FD9999A);
        *(vu0_q *)(*p + 0x10) = *(vu0_q *)(obj + 0x10);
        *(vu0_q *)(*p + 0xF0) = *(vu0_q *)(obj + 0xF0);
        *(vu0_q *)(*p + 0x10) = vu0_add_z(*(vu0_q *)(*p + 0x10), delta);
        *(f32 *)(*p + 0xF8) = func_00454328(*(f32 *)(*p + 0xF8), i * step * radians);
    }
}
    p++;
    if (++i < 8)
        goto loop;
}
