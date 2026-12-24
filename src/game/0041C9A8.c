/* cflags: @divpad -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"

extern s32 func_00472590(s32, s32);
extern f32 func_004725D8(f32, f32);
extern void func_00472798(vu0_q *, f32, f32);
extern s32 func_004929D8(vu0_q *, vu0_q *, s32, s32, s32, f32, f32);

/* Dot product of two vectors. */
static __inline__ f32 dot(vu0_q a, vu0_q b)
{
    vu0_q saved[1];
    s32 acc;
    vu0_q sum = vu0_sum_acc(vu0_mul(a, b), vu0_ones(), acc);

    saved[0] = sum;
    return vu0_read_x(sum);
}

/* Moves a point. */
static __inline__ void move(vu0_q *point, const vu0_q *offset)
{
    *point = vu0_add_xyz(*point, *offset);
}

/* Throws five to ten sparks from a point to the side that a direction points to. */
void func_0041C9A8(s32 unused, vu0_q position, vu0_q direction)
{
    s32 count = func_00472590(5, 10);
    s32 i;
    vu0_q base, start, velocity;

    base = vu0_scale_xyz(direction, vu0_float_x(func_004725D8(10.0f, 15.0f) * 0.016666668f));
    base = vu0_add_z(base, vu0_const_x(0x3D99999A));
    for (i = 0; i < count; i++) {
        f32 x = func_004725D8(-7.0f, 7.0f) * 0.016666668f;
        f32 y = func_004725D8(-7.0f, 7.0f) * 0.016666668f;
        f32 z = func_004725D8(-7.0f, 7.0f) * 0.016666668f;
        vu0_q offset = pcpyld_asm(vu0_z_float_q(z), vu0_xy_mixed(x, y));

        if (dot(offset, direction) > 0.0f) {
            offset = vu0_neg_xyz(offset);
        }
        velocity = vu0_add_xyz(base, offset);
        func_00472798(&start, 0.0f, 0.1f);
        move(&start, &position);
        func_004929D8(&start, &velocity, func_00472590(30, 60) & 0xFF, 0x804065FF, 1, 0.005f, 0.0f);
    }
}
