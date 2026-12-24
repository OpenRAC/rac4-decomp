/* cflags: @divpad -G16 -mvu0-use-vf0-vf4 */
#include "common.h"
#include "vu0.h"

typedef struct {
    u8 pad0[0x10];
    vu0_q f10;
    u8 pad20[0xA0];
    vu0_q fC0[3];
} Moby;

f32 D_0021E9F0[4] = { 1.4f, 1.35f, 1.23f, 0.9f };

/* Lays out the fourteen corners of a ribbon across an object: seven rows of two, wider towards the middle. */
s32 func_00435460(Moby *moby, vu0_q *out) {
    vu0_q *basis = moby->fC0;
    vu0_q up = vu0_scale_xyz(basis[2], vu0_const_x(0x3F800000));
    vu0_q side = basis[1];
    s32 row;
    s32 edge;
    s32 rows = 7;
    s32 middle = rows / 2;

    up = vu0_scale_xyz(up, vu0_const_x(0x3EAAAAAB));
    for (row = 0; row < rows; row++) {
        vu0_q centre = vu0_add_xyz(moby->f10, vu0_scale_xyz(up, vu0_float_x(middle - row)));

        for (edge = 0; edge < 2; edge++) {
            f32 sign = (edge & 1) ? 1.0f : -1.0f;

            out[row * 2 + edge] = vu0_add_xyz(centre, vu0_scale_xyz(vu0_scale_xyz(side, vu0_load_x(D_0021E9F0[abs_asm(middle - row)])), vu0_float_x(sign)));
        }
    }
    return rows * 2;
}
