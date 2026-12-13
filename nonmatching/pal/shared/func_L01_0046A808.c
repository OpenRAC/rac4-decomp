/* cflags: -mvu0-use-vf0-vf5 */
/* PAL SCES_532.85 near miss. BYTES 66/456 (24 words differ).
 * First differing words at +0x88, +0x94, +0x9C, +0xA4.
 * Review instruction order.
 * Reproduce with python3 tools/check_func.py --version pal func_L01_0046A808 nonmatching/pal/shared/func_L01_0046A808.c --diff
 */
#include "vu0.h"
typedef struct {
    u8 pad[24];
    int id;
} Hit;
extern Hit D_L01_00242440;
extern void func_L01_00597238(u8 *, vu0_q *, vu0_q *, int, int, int, int, f32, f32);
void func_L01_0046A808(u8 *obj, vu0_q a, vu0_q b, f32 f) {
    vu0_q x, y;
    u8 *p = *(u8 **)(obj + 0xac);
    int i;
    if (p[0x502]) {
        for (i = 0; i < 4.0f; i++) {
            f32 t = i * 0.25f;
            s64 bits = vu0_bits(t);
            vu0_q w = vu0_scalar(bits);
            vu0_q old = vu0_scale_xyz(*(vu0_q *)(p + 0x4d0), w);
            f32 u = 1.0f - t;
            vu0_q v = vu0_scalar(*(s32 *)&u);
            x = vu0_add_xyz(vu0_scale_xyz(a, v), old);
            y = vu0_add_xyz(vu0_scale_xyz(b, v), vu0_scale_xyz(*(vu0_q *)(p + 0x4e0), w));
            func_L01_00597238(obj, &x, &y, 0x801, 0, 1, 0, f, 1.0f);
            if (D_L01_00242440.id == *(int *)(p + 0x320))
                p[0x504] = 1;
        }
    } else {
        func_L01_00597238(obj, &a, &b, 0x801, 0, 1, 0, f, 1.0f);
        if (D_L01_00242440.id == *(int *)(p + 0x320))
            p[0x504] = 1;
    }
    *(vu0_q *)(p + 0x4d0) = a;
    *(vu0_q *)(p + 0x4e0) = b;
    p[0x502] = 1;
}
