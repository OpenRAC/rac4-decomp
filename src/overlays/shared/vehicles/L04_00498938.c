/* cflags: -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"

typedef struct {
    u8 pad0[0x10];
    vu0_q f10;
} Moby;

typedef struct {
    u8 pad0[0x8C];
    u8 *f8C;
} TextureTable;

f32 D_00221B08 = 7.0f;
f32 D_00221B0C = 0.2f;
extern s32 D_00222550[2];
extern TextureTable D_00295458;

extern void func_00414EC8(vu0_q *, s32, s32, f32, f32);
extern s32 rand_int(s32, s32);
extern f32 rand_range(f32, f32);
extern f32 rand_angle(void);
extern vu0_q func_00477B90(f32);
extern s32 func_0047BDC0(vu0_q, f32, f32 *);
extern void func_00492D80(vu0_q *, vu0_q *, s32, s32);
extern void particle_spawn_drifting_puff(vu0_q *, f32 *, s32, f32, f32);
extern u8 *func_00494FC8(vu0_q *, vu0_q *, s32, s32, u32, u32, f32, f32, f32, s32);

/* A vector less another one, x, y and z. */
static __inline__ vu0_q minus(const vu0_q *a, vu0_q b)
{
    return vu0_sub_xyz(*a, b);
}

/* Splash around a vehicle that is in view: rings and ripples beside it, and droplets that fly off with two trails each. */
void func_L04_00498938(Moby *moby, vu0_q *offset, s32 ripples, s32 droplets, s32 rings)
{
    vu0_q pos;
    s32 i, j, k;

    if (func_0047BDC0(vu0_set_w(moby->f10, vu0_w_const(0x40A0)), 32.0f, NULL) > 0) {
        for (i = 0; i < rings; i++) {
            vu0_q at = moby->f10;

            pos = vu0_add_xyz(*offset, at);
            func_00414EC8(&pos, 3, 1, rand_range(D_00221B08 * 0.75f, D_00221B08 * 1.25f), 1.025f);
        }
        for (j = 0; j < ripples; j++) {
            f32 size;
            vu0_q shift = *offset;

            pos = vu0_add_xyz(moby->f10, shift);
            shift = func_00477B90(0.1f);
            pos = vu0_add_xy(pos, shift);
            pos = vu0_add_z(pos, vu0_lit_x(0.04f));
            size = rand_range(0.3f, 0.6f) * D_00221B08;
            particle_spawn_drifting_puff(&pos, NULL, -1, size, rand_range(0.04f, 0.07f) * 210000.0f);
        }
        for (k = 0; k < droplets; k++) {
            f32 pair[2];
            s32 vf15;
            vu0_q velocity, back, ahead, more;
            vu0_q *way = &velocity;
            vu0_q *behind = &back;
            vu0_q *before = &ahead;
            vu0_q *at = &pos;
            f32 speed, side, front, z, out, down;
            u8 *particle;
            f32 angle = rand_angle();

            speed = rand_range(0.033333335f, 0.083333336f);
            vu0_sin_cos(angle, pair, vf15);
            side = pair[0] * speed;
            front = pair[1] * speed;
            z = rand_range(0.06666667f, 0.116666675f);
            velocity = vu0_pack(vu0_xy_floats(front, side), vu0_z_float(z));
            out = vec_x(velocity) * 8.0f;
            down = -rand_range(0.0f, 0.2f);
            pos = vu0_add_xyz(moby->f10, vu0_join(vu0_quad_floats(out, out), vu0_z_float_q(down)));
            back = minus((vu0_q *)D_00222550, velocity);
            more = vu0_lit_x(1.3f);
            back = vu0_set_zw(back, velocity);
            back = vu0_scale_xyz(back, more);
            ahead = vu0_scale_xyz(velocity, more);
            back = vu0_scale_z(back, vu0_lit_x(1.2f));
            ahead = vu0_scale_z(ahead, vu0_lit_x(1.3f));
            func_00492D80(at, behind, 0, rand_int(60, 120));
            func_00492D80(at, before, 0, rand_int(60, 120));
            {
                s32 life = rand_int(60, 120);
                f32 end = D_00221B0C * 210000.0f;

                particle = func_00494FC8(at, way, life, 2, 0x80808080, 0x808080, end,
                                         rand_range(D_00221B0C * 0.5f, D_00221B0C) * 210000.0f, 10.0f, 0);
            }
            if (particle != NULL) {
                particle[3] = 0x44;
                particle[2] = *D_00295458.f8C;
            }
        }
    }
}
