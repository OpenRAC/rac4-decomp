/* cflags: @divpad -mvu0-use-vf0-vf7 */
#include "common.h"
#include "vu0.h"

extern vu0_q *D_00222B10;
extern u32 *D_00222B14;
extern f32 (*D_00222B18)[2];
extern vu0_q D_002301C0[];
extern vu0_q D_00221A00[];
extern vu0_q D_00221A20[];
vu0_q *D_00221A10 = D_00221A00;
vu0_q *D_00221A30 = D_00221A20;
vu0_q func_L01_0047B140(vu0_q, f32);

/* A vector scaled to length 1; a zero vector stays zero. */
static __inline__ vu0_q unit_of(vu0_q v) {
    vu0_q r = v;

    vu0_normalize(&r);
    return r;
}

/* Fills the corners, colours and texture places of a ribbon of two quads that faces the camera and fades out at its end. */
void func_L01_0047C448(vu0_q start, u32 color, f32 width, f32 lift) {
    vu0_q next = func_L01_0047B140(start, 30.0f);
    vu0_q dir = unit_of(vu0_sub_xyz(D_002301C0[0], start));
    vu0_q side;

    side = vu0_cross_xyz(*D_00221A10, dir, *D_00221A10);
    start = vu0_add_xyz(start, vu0_scale_xyz(*D_00221A30, vu0_float_x(lift)));
    side = vu0_scale_xyz(side, vu0_float_x(width));
    D_00222B10[0] = vu0_add_xyz(start, side);
    D_00222B10[1] = vu0_sub_xyz(start, side);
    D_00222B10[2] = vu0_add_xyz(next, side);
    D_00222B10[3] = vu0_sub_xyz(next, side);
    D_00222B18[0][0] = 0.0f;
    D_00222B18[1][0] = 1.0f;
    D_00222B18[2][0] = 0.0f;
    D_00222B18[3][0] = 1.0f;
    D_00222B18[0][1] = 0.0f;
    D_00222B18[1][1] = 0.0f;
    D_00222B18[2][1] = 1.0f;
    D_00222B18[3][1] = 1.0f;
    D_00222B14[0] = color;
    D_00222B14[1] = color;
    D_00222B14[2] = color;
    D_00222B14[3] = color;
    start = func_L01_0047B140(next, 10.0f);
    D_00222B10[4] = vu0_add_xyz(start, side);
    D_00222B10[5] = vu0_sub_xyz(start, side);
    D_00222B18[4][0] = 0.0f;
    D_00222B18[5][0] = 1.0f;
    D_00222B18[4][1] = 0.0f;
    D_00222B18[5][1] = 0.0f;
    D_00222B14[4] = color & 0xFFFFFF;
    D_00222B14[5] = color & 0xFFFFFF;
}
