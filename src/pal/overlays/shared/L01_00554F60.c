/* cflags: -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"

extern void func_00473078(vu0_q *, f32, f32);
extern f32 func_00472EB8(f32, f32);
extern s32 func_00472E70(s32, s32);
extern s32 func_00472E40(s32);
extern u8 *func_00495C00(vu0_q *, vu0_q *, s32, s32, u32, u32, f32, f32, f32, s32);
extern u8 *D_00298A58[];
extern s32 D_L01_0021E710[2];

/* How far a vector goes along a direction. */
static __inline__ f32 along(vu0_q v, vu0_q way) {
    vu0_q saved[1];

    saved[0] = vu0_reduce_xyz(vu0_mul(v, way), vu0_ones());
    return vu0_read_x(saved[0]);
}
/* The part of a vector that is square to a unit direction. */
static __inline__ vu0_q without(vu0_q v, vu0_q way) {
    return vu0_sub_xyz(v, vu0_scale(way, vu0_float_x(along(v, way))));
}

/* Throws a number of spinning sprites from a point, with random velocities around a surface normal. */
void func_L01_00554F60(u8 *moby, vu0_q *position, vu0_q *normal, s32 kind, s32 count, s32 low, s32 high,
                       f32 spread, f32 height, f32 rise, f32 rise_high, f32 size, f32 size_high, f32 gravity) {
    vu0_q velocity;
    vu0_q start = *position;
    s32 flat = 0;
    s32 i;

    if (normal == 0) {
        normal = (vu0_q *)D_L01_0021E710;
        flat = 1;
    }
    for (i = 0; i < count; i++) {
        f32 push, grow;
        s32 lo, hi;
        u32 color;
        u8 *particle;

        func_00473078(&velocity, spread * 0.020000001f, height * 0.020000001f);
        if (flat) {
            velocity = vu0_set_z(velocity, vu0_lit_x(0.0f));
        } else {
            velocity = without(velocity, *normal);
        }
        push = func_00472EB8(rise, rise_high) * 0.020000001f;
        velocity = vu0_add_xyz(vu0_scale_xyz(*normal, vu0_float_x(push)), velocity);
        grow = func_00472EB8(size, size_high) * 210000.0f;
        lo = (func_00472E70(low, high) * 5 + 2) / 6;
        hi = func_00472E70(-2, 2);
        switch (kind) {
        case 2:
            color = func_00472E40(3) ? 0x364E4E : 0x688383;
            break;
        case 3:
            color = func_00472E40(3) ? 0x605129 : 0x5A523E;
            break;
        case 1:
        default:
            color = func_00472E40(3) ? 0x263438 : 0x273538;
            break;
        }
        color = (color & 0xFFFFFF) | 0x7F000000;
        particle = func_00495C00(&start, &velocity, lo, hi, color, color, grow, grow, gravity, 0);
        if (particle != 0) {
            particle[2] = D_00298A58[0x61][func_00472E40(3) + 0xA];
            particle[3] = 0x44;
        }
    }
}
