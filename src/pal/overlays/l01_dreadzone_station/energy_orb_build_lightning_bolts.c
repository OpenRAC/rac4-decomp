/* cflags: @divpad -mvu0-use-vf0-vf4 */
#include "common.h"
#include "vu0.h"
#include "vu0_fixed.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"

typedef struct {
    vu0_q points[32];
    vu0_q velocities[32];
    vu0_q fork_points[4][4];
    vu0_q fork_velocities[4][4];
    f32 angle[4];
} Strand;

typedef struct {
    u8 pad00[8];
    s32 life;
    u8 pad0C[0x22 - 0xC];
    s16 timer;
    u8 pad24[4];
    u8 fork_start[4];
    u8 pad2C[4];
    Strand strands[2];
} Vars;

typedef struct {
    u8 pad00[0x10];
    vu0_q position;
    u8 pad20[0xAC - 0x20];
    Vars *vars;
    u8 padB0[0xF0 - 0xB0];
    f32 angle[4];
} Moby;

f32 energy_orb_bolt_jitter_radius = 0.3f;
f32 energy_orb_bolt_drift_speed = 1.0f;
s32 energy_orb_spark_first_color = 0x10806080;
s32 energy_orb_spark_second_color = 0x10806060;
f32 D_00222780 = 2.0f;
s32 energy_orb_spark_texture_id = 0x18;
s32 energy_orb_spark_alternate_texture_id = 0x35;
s32 energy_orb_bolt_min_frames[1] = { 0x14 };
s32 energy_orb_bolt_max_frames[1] = { 0x50 };
extern vu0_q camera_position;

extern s32 rand_below_pal(s32);
extern s32 rand_int_pal(s32, s32);
extern f32 rand_range_pal(f32, f32);
extern f32 rand_range_signed_pal(f32, f32);
extern f32 rand_angle_pal(void);
extern void vector_random_in_shell(vu0_q *, f32, f32);
extern s32 particle_spawn_type2(vu0_q *, vu0_q *, vu0_q *, u32, u32, s32, s32, s32, s32);

/* A number of 60 Hz frames in 50 Hz frames. */
static __inline__ s32 frames_50(s32 n) {
    return (n * 5 + 2) / 6;
}

/* Goes over an array's n elements, which need no start value. */
static __inline__ void construct(s32 n) {
    s32 left;

    for (left = n - 1; left != -1; left--) {
    }
}

/* v with a height added. */
static __inline__ vu0_q raise(vu0_q v, f32 height) {
    return vu0_add_y(v, vu0_float_x(height));
}

/* A matrix without a position, from three angles. */
static __inline__ void euler_matrix(vu0_q *m, const f32 *angle) {
    f32 sc[2];
    vu0_q lanes;
    s32 vf15;
    f32 sx, cx, sy, cy, sz, cz, sxsy, cxsy;

    lanes = vu0_call_c60(angle[0], vf15);
    sc[0] = vec_x(lanes);
    sc[1] = vec_x(__builtin_prot3w(lanes));
    sx = sc[0];
    cx = sc[1];
    lanes = vu0_call_c60(angle[1], vf15);
    sc[0] = vec_x(lanes);
    sc[1] = vec_x(__builtin_prot3w(lanes));
    sy = sc[0];
    cy = sc[1];
    lanes = vu0_call_c60(angle[2], vf15);
    sc[0] = vec_x(lanes);
    sc[1] = vec_x(__builtin_prot3w(lanes));
    sz = sc[0];
    cz = sc[1];
    sxsy = sx * sy;
    cxsy = cx * sy;
    m[0] = vu0_join(vu0_quad_floats(cy * cz, cy * sz), vu0_z_and_zero(-sy));
    m[1] = vu0_join(vu0_quad_floats(cz * sxsy - cx * sz, cx * cz + sxsy * sz), vu0_z_and_zero(cy * sx));
    m[2] = vu0_join(vu0_quad_floats(cxsy * cz + sx * sz, -cz * sx + cxsy * sz), vu0_z_and_zero(cx * cy));
    vu0_store_unit(&m[3]);
}

/* A vector by its address. */
static __inline__ vu0_q load(const vu0_q *p) {
    return *p;
}

/* Copies a vector. */
static __inline__ void copy(vu0_q *out, const vu0_q *v) {
    *out = *v;
}

/* A third of a vector. */
static __inline__ vu0_q third(vu0_q v) {
    return vu0_scale_lit(v, 0.333f);
}

/* A point turned by a matrix. */
static __inline__ void place(vu0_q *out, vu0_q v, const vu0_q *m) {
    vu0_q turned[1];

    turned[0] = vu0_turn4(v, m);
    *out = turned[0];
}

/* The distance of two points in the plane. */
static __inline__ f32 distance_xy(vu0_q a, vu0_q b) {
    vu0_q saved[2];
    vu0_q way = vu0_sub_xyz(a, b);
    vu0_q root = vu0_sqrt(vu0_sum_xy(vu0_mul(way, way)), saved);

    return vu0_read_x(root);
}

/* Builds two forked lightning bolts from the same random points, with a random life and, away from the camera, sparks along
 * each of them. */
void energy_orb_build_lightning_bolts(Moby *moby) {
    vu0_q points[32];
    vu0_q velocities[32];
    Vars *vars;
    f32 length;
    s32 i;

    moby->position = vu0_set_w(moby->position, vu0_w_const(0x3F80));
    vars = moby->vars;
    vars->timer = rand_int_pal(frames_50(energy_orb_bolt_min_frames[0]), frames_50(energy_orb_bolt_max_frames[0]));
    vars->life = vars->timer;
    length = rand_range_pal(4.0f, 5.0f);
    construct(32);
    construct(32);
    for (i = 0; i < 32; i++) {
        f32 along = (f32)i / 31.0f;

        along = (0.5f - along) * length;
        if (i < 3 || i > 28) {
            qzero_r(&points[i]);
            qzero_r(&velocities[i]);
        } else {
            vector_random_in_shell(&points[i], 0.0f, energy_orb_bolt_jitter_radius);
            vector_random_in_shell(&velocities[i], 0.0f, energy_orb_bolt_drift_speed * 0.020000001f);
        }
        points[i] = raise(points[i], along);
        points[i] = vu0_set_w(points[i], vu0_w_const(0x3F80));
    }
    {
        s32 i;

        for (i = 0; i < 32; i++) {
            if (i == 0 || i == 31) {
                copy(&vars->strands[0].points[i], &points[i]);
                copy(&vars->strands[0].velocities[i], &velocities[i]);
            } else {
                vu0_q sum;

                sum = vu0_add_apart_xyz(*(points + i - 1), load(&points[i]));
                sum = vu0_add_apart_xyz(sum, *(points + i + 1));
                *(vars->strands[0].points + i) = third(sum);
                sum = vu0_add_apart_xyz(*(velocities + (i - 1)), load(&velocities[i]));
                sum = vu0_add_apart_xyz(sum, *(velocities + (i + 1)));
                *(vars->strands[0].velocities + i) = third(sum);
            }
        }
    }
    {
        s32 i;

        for (i = 0; i < 32; i++) {
            if (i == 0 || i == 31) {
                copy(&vars->strands[1].points[i], &points[i]);
                copy(&vars->strands[1].velocities[i], &velocities[i]);
            } else {
                vu0_q sum;

                sum = vu0_add_apart_xyz(*(points + i - 1), load(&points[i]));
                sum = vu0_add_apart_xyz(sum, *(points + i + 1));
                *(vars->strands[1].points + i) = third(sum);
                sum = vu0_add_apart_xyz(*(velocities + (i - 1)), load(&velocities[i]));
                sum = vu0_add_apart_xyz(sum, *(velocities + (i + 1)));
                *(vars->strands[1].velocities + i) = third(sum);
            }
        }
    }
    {
        s32 fork = 0;

        while (fork < 4) {
            vu0_q direction;
            s32 start;
            s32 segment;

            vector_random_in_shell(&direction, energy_orb_bolt_jitter_radius, energy_orb_bolt_jitter_radius);
            start = (s32)rand_range_pal((f32)fork * 6.0f, (f32)(fork + 1) * 6.0f) + 4;
            vars->fork_start[fork] = start;
            copy(&vars->strands[0].fork_points[0][fork], &vars->strands[0].points[start]);
            copy(&vars->strands[0].fork_velocities[0][fork], &vars->strands[0].velocities[start]);
            for (segment = 1; segment < 4; segment++) {
                vu0_q jitter;

                vector_random_in_shell(&jitter, 0.1f, 0.1f);
                vector_random_in_shell(&vars->strands[0].fork_velocities[segment][fork], 0.0f, energy_orb_bolt_drift_speed * 0.020000001f);
                *(vars->strands[0].fork_points[segment] + fork) = vu0_add_xyz(*(vars->strands[0].fork_points[segment - 1] + fork), direction);
                *(vars->strands[0].fork_points[segment] + fork) = vu0_add_xyz(*(vars->strands[0].fork_points[segment] + fork), jitter);
            }
            fork++;
        }
    }
    {
        s32 fork = 0;

        while (fork < 4) {
            vu0_q direction;
            s32 start;
            s32 segment;

            vector_random_in_shell(&direction, energy_orb_bolt_jitter_radius, energy_orb_bolt_jitter_radius);
            start = (s32)rand_range_pal((f32)fork * 6.0f, (f32)(fork + 1) * 6.0f) + 4;
            vars->fork_start[fork] = start;
            copy(&vars->strands[1].fork_points[0][fork], &vars->strands[1].points[start]);
            copy(&vars->strands[1].fork_velocities[0][fork], &vars->strands[1].velocities[start]);
            for (segment = 1; segment < 4; segment++) {
                vu0_q jitter;

                vector_random_in_shell(&jitter, 0.1f, 0.1f);
                vector_random_in_shell(&vars->strands[1].fork_velocities[segment][fork], 0.0f, energy_orb_bolt_drift_speed * 0.020000001f);
                *(vars->strands[1].fork_points[segment] + fork) = vu0_add_xyz(*(vars->strands[1].fork_points[segment - 1] + fork), direction);
                *(vars->strands[1].fork_points[segment] + fork) = vu0_add_xyz(*(vars->strands[1].fork_points[segment] + fork), jitter);
            }
            fork++;
        }
    }
    {
        f32 distance = distance_xy(moby->position, camera_position);

        if (distance >= 4.0f) {
            vu0_q matrix[4];
            s32 i;
            s32 j;

            vars->strands[0].angle[2] = moby->angle[2];
            vars->strands[0].angle[1] = moby->angle[1];
            vars->strands[0].angle[1] += rand_range_signed_pal(0.0f, 30.0f) * 0.017453292f;
            vars->strands[0].angle[0] = rand_angle_pal();
            euler_matrix(matrix, vars->strands[0].angle);
            for (i = 0; i < 32; i += 8) {
                vu0_q position;
                vu0_q velocity;
                s32 texture;

                place(&position, *(vars->strands[0].points + i), matrix);
                copy(&velocity, &vars->strands[0].velocities[i]);
                velocity = vu0_set_w(velocity, vu0_load_w(D_00222780));
                texture = rand_below_pal(2) ? energy_orb_spark_texture_id : energy_orb_spark_alternate_texture_id;
                particle_spawn_type2(&position, &velocity, &velocity, energy_orb_spark_first_color, energy_orb_spark_second_color, i >> 1, 0xF,
                    frames_50(rand_below_pal(10) + 20), texture);
            }
            for (j = 0; j < 2; j++) {
                vu0_q position;
                vu0_q velocity;

                place(&position, *(vars->strands[0].fork_points[3] + j), matrix);
                copy(&velocity, &vars->strands[0].fork_velocities[3][j]);
                velocity = vu0_set_w(velocity, vu0_load_w(D_00222780));
                rand_below_pal(2);
                particle_spawn_type2(&position, &velocity, &velocity, energy_orb_spark_first_color, energy_orb_spark_second_color, vars->fork_start[j] >> 1, 0xF,
                    frames_50(rand_below_pal(10) + 20), energy_orb_spark_alternate_texture_id);
            }
        }
    }
    {
        f32 distance = distance_xy(moby->position, camera_position);

        if (distance >= 4.0f) {
            vu0_q matrix[4];
            s32 i;
            s32 j;

            vars->strands[1].angle[2] = moby->angle[2];
            vars->strands[1].angle[1] = moby->angle[1];
            vars->strands[1].angle[1] += rand_range_signed_pal(0.0f, 30.0f) * 0.017453292f;
            vars->strands[1].angle[0] = rand_angle_pal();
            euler_matrix(matrix, vars->strands[1].angle);
            for (i = 0; i < 32; i += 8) {
                vu0_q position;
                vu0_q velocity;
                s32 texture;

                place(&position, *(vars->strands[1].points + i), matrix);
                copy(&velocity, &vars->strands[1].velocities[i]);
                velocity = vu0_set_w(velocity, vu0_load_w(D_00222780));
                texture = rand_below_pal(2) ? energy_orb_spark_texture_id : energy_orb_spark_alternate_texture_id;
                particle_spawn_type2(&position, &velocity, &velocity, energy_orb_spark_first_color, energy_orb_spark_second_color, i >> 1, 0xF,
                    frames_50(rand_below_pal(10) + 20), texture);
            }
            for (j = 0; j < 2; j++) {
                vu0_q position;
                vu0_q velocity;

                place(&position, *(vars->strands[1].fork_points[3] + j), matrix);
                copy(&velocity, &vars->strands[1].fork_velocities[3][j]);
                velocity = vu0_set_w(velocity, vu0_load_w(D_00222780));
                rand_below_pal(2);
                particle_spawn_type2(&position, &velocity, &velocity, energy_orb_spark_first_color, energy_orb_spark_second_color, vars->fork_start[j] >> 1, 0xF,
                    frames_50(rand_below_pal(10) + 20), energy_orb_spark_alternate_texture_id);
            }
        }
    }
}
