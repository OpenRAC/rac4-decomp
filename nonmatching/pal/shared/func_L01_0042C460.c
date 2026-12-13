/* cflags: -mvu0-use-vf0-vf3 -fno-schedule-insns2 */
/* PAL SCES_532.85 near miss. BYTES 24/332 (8 words differ).
 * First differing words at +0xC, +0x10, +0xE0, +0xE4.
 * Review instruction order.
 * Reproduce with python3 tools/check_func.py --version pal func_L01_0042C460 nonmatching/pal/shared/func_L01_0042C460.c --diff
 */
#include "vu0.h"

extern void func_L01_0042C160(u8 *);
extern void func_L01_0042C3A0(u8 *);
extern u8 D_L01_00222B9C[];
extern void func_L01_0042C5B0(void);
extern void func_00449A28(u8 *, void (*)(void), u8 *);
extern void func_0046C6B0(u8 *);

void func_L01_0042C460(u8 *p) {
    u8 *s = *(u8 **)(p + 0xAC);
    s32 init;
    void (*cb)(void);
    s32 near;
    vu0_q pos, d;
    union {
        vu0_q q;
        f32 x;
    } length;
    f32 r;
    if (!p[0x20]) {
        if ((p[0xBE] ^ 1) & 1) {
            p[0xBE] |= 1;
            init = 1;
        } else
            init = 0;
        if (init)
            func_L01_0042C160(p);
        pos = *(vu0_q *)(p + 0x10);
        d = vu0_sub_xyz(pos, *(vu0_q *)(s + 0x70));
        length.q = vu0_sum_xy(vu0_mul(d, d));
        r = *(f32 *)(s + 0xAC);
        near = 1;
        if (!(vu0_read_x(length.q) < r * r))
            near = 0;
        if (near & 255) {
            *(vu0_q *)(p + 0x10) = vu0_add_xyz(pos, *(vu0_q *)s);
            func_L01_0042C3A0(p);
        } else {
            *(vu0_q *)(p + 0x10) = vu0_add_xyz(*(vu0_q *)(s + 0x70), vu0_scale_f(*(vu0_q *)(s + 0x90), r));
        }
        cb = func_L01_0042C5B0;
        (*(s32 *)(s + 0xA8))++;
        func_00449A28(D_L01_00222B9C, cb, p);
        if (*(u16 *)(p + 0x6A) >= 76) {
            func_0046C6B0(p);
            return;
        }
    }
    if (*(u16 *)(p + 0x6A) < 0xFFFF)
        (*(u16 *)(p + 0x6A))++;
}
