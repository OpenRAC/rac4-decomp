/* cflags: @divpad -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "vu0_fixed.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"

typedef struct {
    u8 pad0[0xC0];
    vu0_q axes[3];
} Moby;

typedef struct {
    u8 pad0[0xD4];
    u8 *kinds;
} Table;

typedef struct {
    u8 pad0[2];
    u8 kind;
} Particle;

u32 D_0021E508[2] = { 0x80805040, 0x40007EFF };
extern Table particle_texture_lists;
extern void sparks_throw_sideways(Moby *, vu0_q, vu0_q);
extern void moby_joint_world_position_pal(Moby *, s32, vu0_q *);
extern s32 rand_below_pal(s32);
extern s32 rand_int_pal(s32, s32);
extern f32 rand_range_pal(f32, f32);
extern void vector_random_speed_pal(vu0_q *, f32, f32);
extern void particle_spawn_flat_ring(vu0_q *, s32, f32, f32, u32, s32, s32, vu0_q, f32, s32);
extern Particle *particle_spawn_size_color_blend(vu0_q *, vu0_q *, s32, s32, u32, u32, s32, f32, f32, f32);

/* A vector scaled to length 1; a zero vector stays zero. */
static __inline__ vu0_q unit_of(vu0_q v) {
    vu0_q r = v;

    vu0_normalize(&r);
    return r;
}

/* A vector times a number. */
static __inline__ vu0_q scaled(vu0_q v, f32 k) {
    return vu0_scale_xyz(v, vu0_float_x(k));
}

/* Bursts at three joints of an object and throws sparks behind it. */
void mine_launcher_spawn_bursts(Moby *moby, s32 sparks, s32 bursts) {
    vu0_q center, point, step;
    s32 i, n;

    moby_joint_world_position_pal(moby, 0, &center);
    step = vu0_zero_r();
    for (i = 2; i < 5; i++) {
        if (bursts != 0) {
            moby_joint_world_position_pal(moby, i, &point);
            particle_spawn_flat_ring(&point, 2, 0.4f, 0.4f, D_0021E508[0], 0, rand_below_pal(5), step, 0.0f, 0);
            {
                vu0_q from = center;
                vu0_q way = unit_of(vu0_sub_xyz(point, from));

                sparks_throw_sideways(moby, point, way);
            }
        }
    }
    if (sparks != 0) {
        vu0_q *axes = moby->axes;

        for (n = 0; n < 1; n++) {
            Particle *spark;

            vector_random_speed_pal(&point, 0.0f, 0.25f);
            point = vu0_add_xyz(point, center);
            vector_random_speed_pal(&step, 0.0f, 0.25f);
            step = scaled(vu0_scale_xyz(vu0_add_xyz(step, axes[1]), vu0_const_x(0xBF800000)), rand_range_pal(2.4f, 15.0f) * 0.020000001f);
            spark = particle_spawn_size_color_blend(&point, &step, (rand_int_pal(13, 23) * 5 + 2) / 6, rand_int_pal(-2, 2),
                rand_below_pal(3) != 0 ? D_0021E508[0] : 0x7F002FFF, D_0021E508[rand_below_pal(2)], 0,
                rand_range_pal(0.15f, 0.25f) * 210000.0f, 0.1f, 15.0f);
            if (spark != 0) {
                spark->kind = particle_texture_lists.kinds[0];
            }
        }
    }
}
