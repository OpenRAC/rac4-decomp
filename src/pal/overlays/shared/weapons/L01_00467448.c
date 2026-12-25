/* cflags: -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "vu0_fixed.h"
#include "names/pal/game.h"

extern u8 *D_00298A58[];
extern s32 func_00472E70(s32, s32);
extern f32 func_00472EB8(f32, f32);
extern void func_00473078(vu0_q *, f32, f32);
extern s32 particle_spawn_streak(vu0_q *, vu0_q *, s32, s32, s32, f32, f32);
extern u8 *func_00495C00(vu0_q *, vu0_q *, s32, s32, u32, u32, f32, f32, f32, s32);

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

/* A vector turned round if it points along a direction. */
static __inline__ vu0_q away_from(vu0_q v, vu0_q direction)
{
    if (dot(v, direction) > 0.0f) {
        v = vu0_neg_xyz(v);
    }
    return v;
}

/* Shows a still glow at a point and throws three to five sparks to the side that a direction points to. */
void func_L01_00467448(vu0_q position, vu0_q direction)
{
    vu0_q still;
    vu0_q start, velocity, base;
    u8 *glow;
    s32 count;
    s32 i;

    still = vu0_zero_r();
    glow = func_00495C00(&position, &still, (func_00472E70(3, 4) * 5 + 2) / 6, func_00472E70(-2, 2), 0x7F4055BF, 0x7F4055BF,
                         105000.0f, 21000.0f, 0.0f, 0);
    if (glow != 0) {
        glow[3] = 0x48;
        glow[2] = D_00298A58[0x1D][1];
    }
    count = func_00472E70(3, 5);
    base = direction;
    base = vu0_scale_xyz(base, vu0_float_x(func_00472EB8(4.0f, 15.0f) * 0.020000001f));
    base = vu0_add_z(base, vu0_const_x(0x3D75C290));
    for (i = 0; i < count; i++) {
        f32 x = func_00472EB8(-3.0f, 3.0f) * 0.020000001f;
        f32 y = func_00472EB8(-3.0f, 3.0f) * 0.020000001f;
        f32 z = func_00472EB8(-3.0f, 3.0f) * 0.020000001f;
        vu0_q offset = pcpyld_asm(vu0_z_float_q(z), vu0_xy_mixed(vu0_bits(x), vu0_bits(y)));

        velocity = vu0_add_xyz(base, away_from(offset, direction));
        func_00473078(&start, 0.0f, 0.1f);
        move(&start, &position);
        particle_spawn_streak(&start, &velocity, (func_00472E70(30, 60) * 5 + 2) / 6 & 0xFF, 0x804065FF, 2, 0.0072000003f, 0.0f);
    }
}
