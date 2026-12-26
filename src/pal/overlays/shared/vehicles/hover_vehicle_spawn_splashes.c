/* cflags: -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/level_04.h"
#include "names/pal/levels.h"

typedef struct {
    u8 pad0[0x10];
    vu0_q position;
} Moby;

typedef struct {
    u8 pad0[0x8C];
    u8 *f8C;
} ParticleTextureTable;

f32 hover_vehicle_splash_size = 7.0f;
f32 D_L04_00221BBC = 0.2f;
extern s32 D_L00_00222390[2];
extern ParticleTextureTable D_00295558;

extern void water_ripple_spawn(vu0_q *, s32, s32, f32, f32);
extern s32 rand_int_pal(s32, s32);
extern f32 rand_range_pal(f32, f32);
extern f32 rand_angle_pal(void);
extern vu0_q vector_random_in_box(f32);
extern s32 camera_test_sphere(vu0_q, f32, f32 *);
extern void particle_spawn_gray_speck(vu0_q *, vu0_q *, s32, s32);
extern void particle_spawn_drifting_puff_pal(vu0_q *, f32 *, s32, f32, f32);
extern u8 *particle_spawn_size_color_blend(vu0_q *, vu0_q *, s32, s32, u32, u32, f32, f32, f32, s32);

/* A number of 60 Hz frames in 50 Hz frames; full is 6. */
static __inline__ s32 frames_50(s32 n, s32 full) {
    return (n * 5 + 2) / full;
}

/* Splash around a vehicle that is in view: rings and ripples beside it, and droplets that fly off with two trails each. */
void hover_vehicle_spawn_splashes(Moby *moby, vu0_q *offset, s32 ripples, s32 droplets, s32 rings)
{
    vu0_q pos;
    s32 i, j, k;

    if (camera_test_sphere(vu0_set_w(moby->position, vu0_w_const(0x40A0)), 32.0f, NULL) > 0) {
        for (i = 0; i < rings; i++) {
            vu0_q at = moby->position;

            pos = vu0_add_xyz(*offset, at);
            water_ripple_spawn(&pos, 3, 1, rand_range_pal(hover_vehicle_splash_size * 0.75f, hover_vehicle_splash_size * 1.25f), 1.025f);
        }
        for (j = 0; j < ripples; j++) {
            f32 size;
            vu0_q shift = *offset;

            pos = vu0_add_xyz(moby->position, shift);
            shift = vector_random_in_box(0.1f);
            pos = vu0_add_xy(pos, shift);
            pos = vu0_add_z(pos, vu0_lit_x(0.04f));
            size = rand_range_pal(0.3f, 0.6f) * hover_vehicle_splash_size;
            particle_spawn_drifting_puff_pal(&pos, NULL, -1, size, rand_range_pal(0.04f, 0.07f) * 210000.0f);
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
            f32 angle = rand_angle_pal();

            speed = rand_range_pal(0.040000003f, 0.10000001f);
            vu0_sin_cos(angle, pair, vf15);
            side = pair[0] * speed;
            front = pair[1] * speed;
            z = rand_range_pal(0.080000006f, 0.14000002f);
            velocity = vu0_pack(vu0_xy_floats(front, side), vu0_z_float(z));
            out = vec_x(velocity) * 8.0f;
            down = -rand_range_pal(0.0f, 0.2f);
            pos = vu0_add_xyz(moby->position, vu0_join(vu0_quad_floats(out, out), vu0_z_float_q(down)));
            {
                const vu0_q *none = (vu0_q *)D_L00_00222390;
                vu0_q v = velocity;

                back = vu0_sub_xyz(*none, v);
            }
            more = vu0_lit_x(1.3f);
            back = vu0_set_zw(back, velocity);
            back = vu0_scale_xyz(back, more);
            ahead = vu0_scale_xyz(velocity, more);
            back = vu0_scale_z(back, vu0_lit_x(1.2f));
            ahead = vu0_scale_z(ahead, vu0_lit_x(1.3f));
            particle_spawn_gray_speck(at, behind, 0, frames_50(rand_int_pal(60, 120), 6));
            particle_spawn_gray_speck(at, before, 0, frames_50(rand_int_pal(60, 120), 6));
            {
                s32 life = frames_50(rand_int_pal(60, 120), 6);
                f32 end = D_L04_00221BBC * 210000.0f;

                particle = particle_spawn_size_color_blend(at, way, life, 2, 0x80808080, 0x808080, end,
                                         rand_range_pal(D_L04_00221BBC * 0.5f, D_L04_00221BBC) * 210000.0f, 10.0f, 0);
            }
            if (particle != NULL) {
                particle[3] = 0x44;
                particle[2] = *D_00295558.f8C;
            }
        }
    }
}
