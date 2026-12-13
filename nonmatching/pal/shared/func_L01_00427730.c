/* cflags: -mvu0-use-vf0-vf2 */
/* PAL SCES_532.85 near miss. BYTES 6/176 (2 words differ).
 * First differing words at +0x7C, +0x80.
 * Review instruction order.
 * Reproduce with python3 tools/check_func.py --version pal func_L01_00427730 nonmatching/pal/shared/func_L01_00427730.c --diff
 */
#include "vu0.h"
extern void func_0046C6B0(u8 *);
extern u8 D_L01_00222BA4[], D_L01_00222B90;
extern void func_L01_004277E8(void), func_L01_00427870(void);
extern void func_00449A28(u8 *, void (*)(void), u8 *);
void func_L01_00427730(u8 *p) {
    u8 **s = *(u8 ***)(p + 0xAC);
    vu0_q v, delta;
    void (*cb)(void);
    if (*s && !*(s32 *)(*s + 0x2F28)) {
        func_0046C6B0(p);
        return;
    }
    if (!p[0x20]) {
        cb = func_L01_004277E8;
        func_00449A28(D_L01_00222BA4, cb, p);
        p[0x20] = 1;
    }
    delta = vu0_scalar(0x40000000);
    v = *(vu0_q *)(*s + 0xA0);
    *(vu0_q *)(p + 0x10) = v;
    *(vu0_q *)(p + 0x10) = vu0_add_z(v, delta);
    cb = func_L01_00427870;
    func_00449A28(&D_L01_00222B90, cb, p);
}
