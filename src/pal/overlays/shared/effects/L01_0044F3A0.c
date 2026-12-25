/* cflags: -O2 -G8 -fopt-stack -mvu0-use-vf0-vf8 */
#include "common.h"
#include "vu0.h"

typedef struct {
    u8 pad00[0x10];
    u8 *x10;
    u8 pad14[0x198 - 0x14];
    u8 *x198;
} TrailParticleTable;

extern TrailParticleTable D_00298A58;
s32 D_L01_002216D8[2] = { 0xDF5786AE, 0xDF2E475C };
extern f32 func_00472EB8(f32, f32);
extern s32 func_00472E40(s32);
extern s32 func_00472E70(s32, s32);
extern u8 *func_00495C00(vu0_q *, vu0_q *, s32, s32, u32, u32, f32, f32, f32, s32);

/* Moves a point by a step. */
static __inline__ void add_to(vu0_q *point, const vu0_q *step) {
    *point = vu0_add_xyz(*point, *step);
}

/* Throws count sprites out of a box around center, each drifting along x, and picks their texture and blend. */
void func_L01_0044F3A0(vu0_q center, s32 count, s32 life, s32 colors, s32 alternate, f32 spread, f32 height)
{
    vu0_q axis = vu0_pack(vu0_pair_const(0x3F800000, 0), vu0_pair_const(0, 0));
    vu0_q position;
    vu0_q velocity;
    s32 i;

    for (i = 0; i < count; i++) {
        f32 speed = func_00472EB8(0.2f, 1.0f) * 0.020000001f;
        s32 color;
        f32 offset;
        s32 spin;
        u8 *particle;

        qzero(&position);
        velocity = vu0_scale_f(axis, speed);
        offset = func_00472EB8(-spread, spread);
        position = vu0_add_x(position, vu0_float_x(offset));
        offset = func_00472EB8(-spread, spread);
        position = vu0_add_y(position, vu0_float_x(offset));
        offset = height + func_00472EB8(-0.15f, 0.15f);
        position = vu0_add_z(position, vu0_float_x(offset));
        add_to(&position, &center);
        color = D_L01_002216D8[func_00472E40(colors)];
        spin = func_00472E70(-2, 2);
        particle = func_00495C00(&position, &velocity, life, spin, color, color & 0xFFFFFF, func_00472EB8(0.7f, 1.25f) * 210000.0f,
                                 630000.0f, 0.25f, 0);
        if (particle != 0) {
            particle[2] = (alternate && func_00472E40(3)) ? D_00298A58.x198[func_00472E70(1, 3)] : D_00298A58.x10[0];
            particle[3] = (alternate && func_00472E40(colors)) ? 0x48 : 0x44;
        }
    }
}
