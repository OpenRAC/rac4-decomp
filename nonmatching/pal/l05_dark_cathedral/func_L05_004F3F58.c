/* cflags: -mno-split-addresses */
/* PAL SCES_532.85 near miss. BYTES 6/552 (2 words differ).
 * First differing words at +0xFC, +0x100.
 * Review instruction order.
 * Reproduce with python3 tools/check_func.py --version pal func_L05_004F3F58 nonmatching/pal/l05_dark_cathedral/func_L05_004F3F58.c --diff
 */
#include "vu0.h"
#include "ee_color.h"
extern vu0_q D_00222A50;
extern int func_L05_004F4FB0(u8 *);
extern f32 func_00489510(u8 *);
extern void func_L00_005EAF80(u8 *, f32, int, int, vu0_q);
extern void func_L01_005B2560(u8 *);
extern void func_00477AD0(u8 *, int);
extern void func_004E2F98(int, int, u8 *, int);
extern void func_0041B550(vu0_q, int, int, int, int, int, int, int, int, int, int, int, int, int, int, int,
                          int, int, int, int, int, int, int, int, int, int, int, int, f32, f32, f32, f32,
                          vu0_q);
extern void func_L05_004F4230(u8 *);
extern void func_L00_005EE5E8(u8 *, int, int);
extern void func_L01_005A5EB0(u8 *);
extern vu0_q func_00475FC0(vu0_q, vu0_q, f32);
void func_L05_004F3F58(u8 *p) {
    u8 *s, *other;
    u64 state;
    if (func_L05_004F4FB0(p))
        return;
    s = *(u8 **)(p + 0xac);
    if (func_00489510(p) == 0.0f)
        func_L00_005EAF80(p, (f32) * (int *)(s + 0x284), *(int *)(s + 0x298), 0x800, (vu0_q)0);
    func_L01_005B2560(p);
    func_00477AD0(p, 0);
    state = *(u32 *)(s + 0x3a0);
    if (state == 0x10001UL)
        func_004E2F98(1, 0, p, 0x2125);
    if (*(f32 *)(s + 0x280) <= 0.0f) {
        int flags = 0x80800;
        vu0_q origin = *(vu0_q *)(*(u8 **)(s + 0x450) + 16);
        func_0041B550(origin, 0, 25, 20, 20, 20, 45, 2, 0, 1, 0, 0, 0, 0, flags, 0, ee_rgb(247, 142, 56),
                      0x63f7, ee_rgb(255, 127, 64), 0x20ff, 0x8fff, ee_rgb(255, 100, 48), 0x7f60a0ff,
                      0x280000ff, ee_rgb(255, 100, 48), 0, 0, 0, 1.0f, 0.0f, 0.0f, 2.0f, D_00222A50);
        func_004E2F98(2, 0, p, 0x2125);
        func_L05_004F4230(p);
    } else {
        func_L00_005EE5E8(p, 5, -1);
        func_L01_005A5EB0(p);
        state = s[0x47d];
        if (state == 0) {
            if ((other = *(u8 **)(s + 0x470))) {
                *(vu0_q *)(s + 0x440) = *(vu0_q *)(other + 0x440);
                s[0x47d] = 1;
            }
        } else if ((other = *(u8 **)(s + 0x470)))
            *(vu0_q *)(s + 0x440) = func_00475FC0(*(vu0_q *)(other + 0x440), *(vu0_q *)(s + 0x440), 0.88f);
    }
}
