/* cflags: @divpad -mvu0-use-vf0-vf7 */
#include "common.h"
#include "vu0.h"

typedef struct {
    f32 u, v;
} TexCoord;

extern vu0_q *D_00222B10;
extern s32 *D_00222B14;
extern TexCoord *D_00222B18;

extern void func_0044D9E8(void *, s32, const void *, const void *, const void *, s32, s32);
extern void func_004FE1B8(vu0_q *, f32);

/* The point v moved by a matrix. */
static __inline__ void put(vu0_q *out, vu0_q v, const vu0_q *m) {
    vu0_q saved[1];

    saved[0] = vu0_turn4(v, m);
    *out = saved[0];
}

/* Draws a surface of revolution in strips: the callbacks give each ring's radius and height, and each corner's colour. */
void func_L01_00555320(void *unused, const vu0_q *place, void (*shape)(f32 *, f32 *, s32, s32, f32),
                       s32 (*shade)(s32, s32, f32), s32 rings, s32 count, f32 phase) {
    vu0_q turn[3];
    TexCoord *spot;
    s32 i, k;

    func_004FE1B8(turn, -6.2831855f / count);
    spot = D_00222B18;
    for (k = 0; k <= count; k++) {
        spot[1].u = spot[0].u = k + -7.0f;
        spot += 2;
    }
    for (i = 0; i <= rings; i++) {
        vu0_q front = vu0_pair_const_q(0, 0x3F800000);
        vu0_q rim = vu0_join(vu0_pair_const_q(0x3F800000, 0x3F800000), front);
        vu0_q size = vu0_join(vu0_pair_const_q(0, 0), front);
        f32 height = i + -7.0f;
        s32 j;

        for (j = 0; j <= count; j++) {
            f32 x, y, across;
            vu0_q corner;

            D_00222B18[j * 2 + (i & 1)].v = height;
            shape(&x, &y, i, j, phase);
            across = y;
            corner = vu0_pair_mixed(x, across);
            corner = vu0_join(corner, vu0_pair_mixed(across, 0.0f));
            size = vu0_set_xyz(size, corner);
            put(&D_00222B10[j * 2 + i], vu0_mul_xyz(rim, size), place);
            if (j != count) {
                s32 color = shade(i, j, phase);

                D_00222B14[j * 2 + i] = color;
                if (j == 0) {
                    D_00222B14[count * 2 + i] = color;
                }
            }
            rim = vu0_turn_self(rim, turn);
        }
        if (i != 0) {
            func_0044D9E8(&D_00222B10, (count + 1) * 2, D_00222B10 + i - 1, D_00222B14 + i - 1, D_00222B18, 1, 1);
        }
    }
}
