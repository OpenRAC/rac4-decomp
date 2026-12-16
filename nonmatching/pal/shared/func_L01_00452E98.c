/* cflags: @divpad -O2 -G8 -fopt-stack -mvu0-use-vf0-vf2 */
/* PAL SCES_532.85 near miss. BYTES 45/332 (13 words differ).
 * First differing words at +0xCC, +0xD0, +0xD4, +0xD8.
 * Review instruction order.
 * Reproduce with python3 tools/check_func.py --version pal func_L01_00452E98 nonmatching/pal/shared/func_L01_00452E98.c --diff
 */
#include "vu0.h"
s32 D_L01_002216B8 = 0x19;
extern void func_L01_00452FE8(u8 *, vu0_q, vu0_q);
void func_L01_00452E98(u8 *p) {
    vu0_q scratch[2], ones, d, *base, *v;
    int i;
    if (!p || p[0x20] == 254 || p[0x20] == 253)
        return;
    if (*(u16 *)(p + 0x34) & 1 || !p[0x23])
        return;
    if (p[0x20] == 1 && (D_L01_002216B8 * 5 + 2) / 6 < *(u16 *)(p + 0x6A))
        return;
    base = *(vu0_q **)(p + 0xAC);
    ones = vu0_ones();
    v = base + 1;
    for (i = 18; i >= 0; i--, v++)
        func_L01_00452FE8(p, v[-1], v[0]);
    v = (vu0_q *)(*(u8 **)((u8 *)base + 0x33C) + 16);
    d = vu0_sub_xyz(base[19], *v);
    scratch[1] = vu0_sqrt_x(scratch, vu0_reduce_xyz(vu0_square(d), ones));
    if (vu0_read_x(scratch[1]) > 0.01f)
        func_L01_00452FE8(p, base[19], *(vu0_q *)(*(u8 **)((u8 *)base + 0x33C) + 16));
}
