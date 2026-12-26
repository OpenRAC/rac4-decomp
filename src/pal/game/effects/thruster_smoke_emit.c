/* cflags: @divpad -mvu0-use-vf0-vf6 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/resident_data.h"

typedef struct {
    vu0_q v;
} Vector;

typedef struct {
    s32 delay;
    u8 pad4[8];
    s32 placed;
    vu0_q last;
} Vars;

typedef struct {
    u8 pad0[0x10];
    vu0_q position;
    u8 pad20[0x8C];
    Vars *vars;
    u8 padB0[0x10];
    vu0_q basis[3];
} Moby;

typedef struct {
    u8 pad0[0x190];
    vu0_q carried;
    u8 pad1A0[0x242C];
    s32 state;
} Hero;

typedef struct {
    u8 pad0[3];
    u8 blend_mode;
} Particle;

extern s32 game_frame_count;
extern Hero *D_0021EE38;
extern s32 rand_below_pal(s32);
extern f32 rand_angle_pal(void);
extern f32 rand_range_pal(f32, f32);
extern void *particle_spawn_trailing_spark(vu0_q *, vu0_q *, s32, s32, s32, s32, f32);
extern Particle *particle_spawn_drifting_smoke(vu0_q *, f32, f32, f32, f32, s32, vu0_q *, s32, s32);

/* The distance between two points. */
static __inline__ f32 distance(const vu0_q *a, const vu0_q *b) {
    vu0_q saved[2];
    vu0_q d = vu0_sub_xyz(*a, *b);

    return vu0_read_x(vu0_sqrt(vu0_sum_own_ones(vu0_mul(d, d)), saved));
}

/* A flat vector of the given length in a direction; its w stays. */
static __inline__ void flat_direction(vu0_q *v, f32 angle, f32 length) {
    f32 heading[2];
    vu0_q lanes;
    s32 vf15;

    lanes = vu0_call_c60(angle, vf15);
    heading[0] = vec_x(lanes);
    heading[1] = vec_x(__builtin_prot3w(lanes));
    *v = vu0_set_xyz(*v, vu0_join(vu0_quad_floats(heading[1] * length, heading[0] * length), vu0_pair_const_q(0, 0)));
}

/* A vector made the given length, or cleared if it has none: vu0_resize_in with
 * the caller's ones, ACC in the slot saved[1] and the cleared vector a value of
 * its own, so that a loop keeps the sum and moves the rest in front of it. */
static __inline__ vu0_q resized(const vu0_q *at, vu0_q weight, f32 length) {
    vu0_q v = *at;
    vu0_q out, r, sum, product;
    vu0_q saved[2];
    s32 nonzero, q;

    product = vu0_mul(v, v);
    sum = vu0_sum_slot_xyz(product, weight, &saved[1]);
    r = v;
    saved[0] = sum;
    nonzero = vu0_resize_test(length, sum, q);
    if (nonzero) {
        vu0_resize_product(out, r, q);
    } else {
        vu0_q zero = vu0_clear_xyz(v);

        out = zero;
    }
    return out;
}

/* Copies a vector. */
static __inline__ void copy(vu0_q *to, const vu0_q *from) {
    *to = *from;
}

/* A vector by the three rows of a matrix: vu0_turn_acc with the vector and ACC as arguments. */
static __inline__ vu0_q turned(vu0_q v, const vu0_q *m, s32 *acc) {
    return vu0_turn_acc(v, m, *acc);
}

/* The way from one point to another. */
static __inline__ vu0_q from_to(const vu0_q *from, const vu0_q *to) {
    vu0_q start = *from;

    return vu0_sub_xyz(*to, start);
}

/* Lowers a point. */
static __inline__ void lower(vu0_q *v, vu0_q by) {
    *v = vu0_sub_z(*v, by);
}

/* Emits the smoke of a thruster's flame behind the nozzle, and more puffs in the gap since the last frame. How much, its
 * colour and its growth follow what the hero does. The first velocity is read before it is set, as on the disc: only its w
 * is left. */
void thruster_smoke_emit(Moby *moby) {
    Vector velocity, position;
    vu0_q delta, flat, ones;
    Vars *vars = moby->vars;
    f32 part, length;
    f32 growth;
    s32 acc;
    s32 i;
    s32 count;
    s32 colour;
    Particle *smoke;

    flat_direction(&velocity.v, rand_angle_pal(), 0.05f);
    lower(&velocity.v, vu0_float_x(-rand_range_pal(0.01f, 0.03f)));
    velocity.v = turned(velocity.v, moby->basis, &acc);
    velocity.v = vu0_add_xyz(velocity.v, D_0021EE38->carried);
    copy(&position.v, &moby->position);
    if (D_0021EE38->state == 125) {
        if (game_frame_count % 3 == 0) {
            particle_spawn_trailing_spark(&position.v, &velocity.v, 0x4F007FFF, 0x1FFFFFFF, 8, 1, 10000.0f);
        }
    } else {
        particle_spawn_trailing_spark(&position.v, &velocity.v, 0x4F007FFF, 0x1FFFFFFF, 8, 1, 10000.0f);
    }
    if (vars->placed) {
        length = distance(&vars->last, &position.v);
        part = length * 0.5f;
        delta = vu0_sub_xyz(vars->last, position.v);
        for (i = 1; i < 2; i++) {
            vu0_q step;

            ones = vu0_ones();
            step = resized(&delta, ones, part * (f32)i);
            step = vu0_add_xyz(position.v, step);
            particle_spawn_trailing_spark(&step, &velocity.v, 0x4F007FFF, 0x1FFFFFFF, 8, 1, 10000.0f);
        }
    }
    vars->delay = rand_below_pal(8);
    flat = vu0_pair_const_q(0, 0);
    velocity.v = vu0_join(flat, vu0_pair_const_q(0xBE99999A, 0x3F800000));
    velocity.v = vu0_turn_acc(velocity.v, moby->basis, acc);
    position.v = vu0_add_xyz(moby->position, velocity.v);
    velocity.v = vu0_join(flat, vu0_pair_const_q(0xBD99999A, 0x3F800000));
    velocity.v = vu0_turn_acc(velocity.v, moby->basis, acc);
    velocity.v = vu0_set_z(velocity.v, vu0_const_x(0x3CCCCCCD));
    velocity.v = vu0_add_xyz(velocity.v, D_0021EE38->carried);
    growth = 1.075f;
    colour = 0x808080;
    if (D_0021EE38->state == 8) {
        velocity.v = vu0_sub_z(velocity.v, vu0_const_x(0x3DCCCCCE));
        colour = 0xA0A0A0;
        growth = 1.0165f;
    }
    if (D_0021EE38->state == 125) {
        velocity.v = vu0_sub_z(velocity.v, vu0_const_x(0x3D75C290));
        colour = 0xA0A0A0;
        growth = 1.037f;
    }
    smoke = particle_spawn_drifting_smoke(&position.v, 0.05f, 1.01f, growth, 30000.0f, 6, &velocity.v, colour, 0);
    if (smoke) {
        smoke->blend_mode = 0x44;
    }
    if (vars->placed) {
        length = distance(&vars->last, &position.v);
        part = length * 0.16667f;
        count = 4;
        if (D_0021EE38->state == 8) {
            count = 2;
        }
        if (D_0021EE38->state == 125) {
            count = 1;
        }
        delta = from_to(&position.v, &vars->last);
        ones = vu0_ones();
        for (i = 1; i < count; i++) {
            vu0_q step;

            step = resized(&delta, ones, part * (f32)i);
            step = vu0_add_xyz(position.v, step);
            smoke = particle_spawn_drifting_smoke(&step, 0.05f, 1.01f, growth, 30000.0f, 6, &velocity.v, colour, 0);
            if (smoke) {
                smoke->blend_mode = 0x44;
            }
        }
    }
    vars->last = position.v;
    vars->placed = 1;
}
