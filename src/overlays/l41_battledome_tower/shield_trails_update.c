/* cflags: -mvu0-use-vf0-vf4 @divpad */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_41.h"
#include "names/levels.h"

typedef struct {
    u8 pad0[2];
    u8 texture;
    u8 pad3;
    s32 color;
    u8 pad8[4];
    f32 size;
} Effect;

typedef struct {
    u8 pad0[8];
    s32 f8;
    u8 padC[0x24];
    vu0_q center;
} Vars;

typedef struct {
    u8 pad0[0xAC];
    Vars *pvars;
} Moby;

extern s32 shield_trail_point_counts[] __attribute__((section(".sdata")));
extern vu0_q shield_trail_points[4][20];
extern vu0_q shield_trail_turn_axes[];
extern u8 *particle_texture_tables[];
f32 shield_radius = 1.0f;
f32 shield_trail_particle_size[1] = {0.6f};
extern s32 shield_trail_particle_alpha;
s32 shield_trail_color = 0x207F7F7F;
s32 shield_trail_glow_alpha = 0x20000000;
f32 D_002213F4 = 1.3f;

extern vu0_q vector_random_in_box(f32);
extern Effect *particle_type_62_spawn(vu0_q *, s32, s32, s32);
extern void shield_trail_draw(vu0_q *, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32);

/* A vector turned 6 degrees backwards around a unit axis. */
static __inline__ void turn_around(vu0_q *out, vu0_q in, vu0_q axis)
{
    f32 vf15;
    vu0_q lanes, quat;

    lanes = vu0_c60_apart_fp(-0.05235988f, vf15);
    quat = vu0_axis_xyz(axis, lanes);
    quat = vu0_sub_y_w(quat, vu0_clear(), lanes);
    *out = vu0_rotate_quat(in, vu0_scale_root2(quat));
}

/* The length of a vector. */
static __inline__ f32 length_of(vu0_q v)
{
    vu0_q saved[2];
    return vu0_read_x(vu0_sqrt(vu0_sum_lo_xyz(vu0_mul(v, v), vu0_ones()), saved));
}

/* The sum of two points, made w = 0.05. */
static __inline__ void point_by(vu0_q *out, vu0_q *a, vu0_q *b)
{
    *out = vu0_add_apart_xyz(*a, *b);
    *out = vu0_set_w(*out, vu0_w_bits(0x3D4CCCCD));
}

/* Moves a point one place down its trail and puts it behind the last ones, around the center. */
static __inline__ void step2(vu0_q *a, vu0_q *b, vu0_q *to, vu0_q center)
{
    *a = *b;
    *to = vu0_add_xyz(center, *a);
    *to = vu0_set_w(*to, vu0_w_bits(0x3D4CCCCD));
}

/* Moves the four trails around the shield, each up to 20 points long, with a
 * jittered head that stays near the shield's radius, and draws them. */
void shield_trails_update(Moby *moby)
{
    Vars *vars = moby->pvars;
    vu0_q trail[20];
    vu0_q center;
    Effect *effect;
    s32 i;
    s32 k;
    s32 n;

    for (k = 19; k != -1; k--) {}
    center = vars->center;
    for (i = 0; i < 4; i++) {
        s32 j;
        s32 last;
        vu0_q jitter;
        f32 length;
        f32 limit;
        vu0_q *end;

        shield_trail_point_counts[i]++;
        if (shield_trail_point_counts[i] >= 20) {
            shield_trail_point_counts[i] = 20;
        }
        n = shield_trail_point_counts[i] - 1;
        for (j = n; j > 0; j--) {
            step2(&shield_trail_points[i][j], &shield_trail_points[i][j - 1], &trail[n - j], center);
        }
        turn_around(&shield_trail_points[i][0], shield_trail_points[i][0], shield_trail_turn_axes[i]);
        jitter = vector_random_in_box(0.025f);
        shield_trail_points[i][0] = vu0_add_xyz(shield_trail_points[i][0], jitter);
        length = length_of(shield_trail_points[i][0]);
        limit = shield_radius * 1.1f;
        if (limit < length) {
            shield_trail_points[i][0] = vu0_scale_xyz(shield_trail_points[i][0], vu0_float_x(limit / length));
        } else {
            limit = shield_radius * 0.9f;
            if (length < limit) {
                shield_trail_points[i][0] = vu0_scale_xyz(shield_trail_points[i][0], vu0_float_x(limit / length));
            }
        }
        point_by(&trail[n], &center, &shield_trail_points[i][0]);
        last = shield_trail_point_counts[i] - 1;
        end = &trail[last];
        effect = particle_type_62_spawn(end, 2, 0, 1);
        if (effect != 0) {
            effect->color = shield_trail_particle_alpha | vars->f8;
            effect->size = shield_trail_particle_size[0] * 210000.0f;
            effect->texture = particle_texture_tables[0x3E][1];
        }
        effect = particle_type_62_spawn(end, 2, 0, 1);
        if (effect != 0) {
            effect->color = 0x407F7F7F;
            effect->size = shield_trail_particle_size[0] * 0.15f * 210000.0f;
        }
        shield_trail_draw(trail, 20, 14, 14, shield_trail_color, shield_trail_color & 0xFFFFFF, shield_trail_glow_alpha | vars->f8, shield_trail_glow_alpha, 0,
                          shield_trail_point_counts[i] - 1, shield_trail_point_counts[i], 0.02f, 0.07f, D_002213F4);
    }
}
