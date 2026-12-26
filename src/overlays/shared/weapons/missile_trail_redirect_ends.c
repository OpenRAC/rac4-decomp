/* cflags: @divpad -mvu0-use-vf0-vf6 */
#include "common.h"
#include "vu0.h"
#include "vu0_fixed.h"
#include "names/game.h"
#include "names/levels.h"

typedef struct {
    u8 pad0[0x20];
    vu0_q position;
    vu0_q velocity;
} Link;

typedef struct {
    u8 pad0[0x4C];
    u8 hit[2];
    u8 pad4E[0x72];
    Link links[2];
} Rope;

extern vu0_q direction_turn_towards(vu0_q, vu0_q, s32, f32);

/* The length of a vector. */
static __inline__ f32 length_of(vu0_q v) {
    vu0_q saved[2];
    s32 acc;
    vu0_q root = vu0_sqrt_slot_x(vu0_sum_acc(vu0_mul(v, v), vu0_ones(), acc), &saved[0]);

    saved[1] = root;
    return vu0_read_x(root);
}

/* The square of a vector's length. */
static __inline__ f32 length_squared(vu0_q v) {
    vu0_q saved[1];
    s32 acc;
    vu0_q sum = vu0_sum_acc(vu0_mul(v, v), vu0_ones(), acc);

    saved[0] = sum;
    return vu0_read_x(sum);
}

/* A vector times a number. */
static __inline__ vu0_q scaled(vu0_q v, f32 k) {
    return vu0_scale_xyz(v, vu0_float_x(k));
}

static __inline__ s32 too_short(const vu0_q *a, const vu0_q *b) {
    s32 r = 0;

    if (length_squared(*a) < 0.001f || length_squared(*b) < 0.001f) {
        r = 1;
    }
    return (u8)r;
}

/* Turns the velocity of each end that was hit towards the other end and keeps its speed. */
void missile_trail_redirect_ends(void *unused, Rope *vars) {
    s32 i;

    vu0_q *velocity = &vars->links[0].velocity;
    for (i = 0; i < 2; i++, velocity += 4) {
        if (vars->hit[i]) {
            f32 speed;
            vu0_q way;

            vars->hit[i] = 0;
            speed = length_of(*velocity);
            *velocity = scaled(*velocity, 1.0f / speed);
            way = vu0_sub_xyz(((Link *)(((i ^ 1) << 6) + (s32)vars))[3].position, velocity[-1]);
            vu0_normalize(&way);
            if (too_short(velocity, &way)) {
                qzero_r(velocity);
            } else {
                *velocity = direction_turn_towards(*velocity, way, 0, -2.0f);
                *velocity = scaled(*velocity, speed);
            }
        }
    }
}
