/* cflags: -mvu0-use-vf0-vf2 */
/* PAL SCES_532.85 near miss. BYTES 9/168 (7 words differ).
 * First differing words at +0x4, +0x20, +0x38, +0x44.
 * Review register allocation.
 * Reproduce with python3 tools/check_func.py --version pal func_L01_005014E8 nonmatching/pal/shared/func_L01_005014E8.c --diff
 */
#include "vu0.h"
extern u8 *func_0046C1F0(s32, s32);
extern void func_00474368(u8 *, s32, s32);
extern void func_L01_00501440(void *);
s32 func_L01_005014E8(vu0_q pos, s32 a, s32 b) {
    vu0_q v = vu0_from_quad(pos);
    u8 *p = func_0046C1F0(0x2760, 16);
    s32 *data;
    if (!p)
        return 0;
    *(vu0_q *)(p + 0x10) = v;
    data = *(s32 **)(p + 0xAC);
    *(vu0_q *)(p + 0x10) = vu0_add_z(v, vu0_scalar(0x3F266666));
    p[0x30] = 255;
    data[2] = a;
    data[1] = b;
    data[0] = 0;
    func_00474368(p, 1, -1);
    func_L01_00501440(p);
    return 1;
}
