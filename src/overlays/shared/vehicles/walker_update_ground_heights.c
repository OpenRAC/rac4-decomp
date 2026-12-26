/* cflags: @divpad -ffast-math -mvu0-use-vf0-vf6 */
#include "common.h"
#include "vu0.h"
#include "vu0_fixed.h"
#include "names/game.h"
#include "names/levels.h"

extern f32 fast_asin(f32);
extern f32 angle_sub(f32, f32);
extern void walker_raise_body(u8 *, u8 *, f32);
extern s32 walker_surface_is_safe(s32);

typedef struct {
    f32 x, y, z, w;
} Vec;

typedef struct {
    char pad0[4];
    f32 f4;
    f32 f8;
    f32 fC;
    f32 ground_height;
    f32 support_height;
    char pad18[0x10];
    f32 f28;
    char pad2C[0x9C];
    s16 foot_surface[4];
    char padD0[0x110];
    Vec hip_offsets[4];
    char pad220[0x50];
    Vec foot_points[4];
    u8 foot_planted[4];
    char pad2B4[0x10];
    s8 f2C4[4];
    f32 f2C8[4];
} Legs;

/* The third side of a triangle, from two sides and the angle between them. */
static inline f32 third_side(f32 a, f32 b, f32 angle) {
    s32 vf15;
    return sqrt_asm(a * a + b * b - 2.0f * a * b * vec_x(vu0_call_c78_lo(angle, vf15)));
}

/* The reciprocal of a count. */
static inline f32 one_over(s32 count) {
    return 1.0f / count;
}

static inline f32 clamp(f32 v) {
    v = v > 1.0f ? 1.0f : v;
    v = v < 0.0f ? 0.0f : v;
    return v;
}

/* The length of a vector. */
static inline f32 length_xyz(vu0_q v) {
    vu0_q saved[2];
    s32 acc;

    return vu0_read_x(vu0_sqrt(vu0_sum_acc(vu0_mul(v, v), vu0_ones(), acc), saved));
}

/* The length of the x and y parts of a vector. */
static inline f32 length_xy(vu0_q v) {
    vu0_q saved[2];

    return vu0_read_x(vu0_sqrt(vu0_sum_xy(vu0_mul(v, v)), saved));
}

/* Averages the four ground points of the legs into the body heights and raises the body by the
   largest amount a planted leg needs. */
void walker_update_ground_heights(u8 *moby, Legs *legs) {
    f32 max_lift = 0.0f;
    vu0_q foot_sum = vu0_zero();
    vu0_q contact_sum;
    s32 count = 0;
    s32 i;

    contact_sum = vu0_zero_r();
    for (i = 0; i < 4; i++) {
        vu0_q point = *(vu0_q *)&legs->foot_points[i];
        vu0_q hip;
        vu0_q away;
        f32 distance;
        foot_sum = vu0_add_xyz(foot_sum, point);
        if (legs->f2C8[i] != 0.0f) {
            foot_sum = vu0_sub_z(foot_sum, vu0_float_x(legs->fC - third_side(legs->f4, legs->f8, legs->f28 - legs->f2C8[i])));
        }
        hip = vu0_turn_point(*(vu0_q *)&legs->hip_offsets[i], (vu0_q *)(moby + 0xC0), *(vu0_q *)(moby + 0x10));
        point = vu0_sub_xyz(point, hip);
        away = vu0_copy(point);
        distance = length_xyz(away);
        if (distance < 1.6f) {
            s32 vf15;
            f32 drop = vec_z(hip) - vu0_lane_z(*(vu0_q *)&legs->foot_points[i]);
            f32 reach = 1.6f;
            f32 angle = angle_sub(1.5707964f, fast_asin(length_xy(away) / reach));
            f32 near;
            f32 span;
            f32 height;
            f32 lift;

            near = distance - 1.15f;
            span = 1.6f - 1.15f;
            near = near / span;
            height = vec_x(vu0_call_c88(angle, vf15)) * 1.6f - drop;
            lift = height * (1.0f - clamp(near));
            if (max_lift < lift) {
                max_lift = lift;
            }
        }
        if (legs->foot_planted[i] != 0 || legs->f2C4[i] >= 0) {
            if (walker_surface_is_safe(legs->foot_surface[i]) != 0) {
                count++;
                contact_sum = vu0_add_xyz(contact_sum, *(vu0_q *)&legs->foot_points[i]);
            }
        }
    }
    foot_sum = vu0_scale_xyz(foot_sum, vu0_lit_x_once(0.25f));
    legs->support_height = vec_z(foot_sum);
    if (count != 0) {
        contact_sum = vu0_scale_xyz(contact_sum, vu0_float_x(one_over(count)));
        legs->ground_height = vu0_lane_z(contact_sum);
    } else {
        legs->ground_height = vu0_load_f(&legs->support_height);
    }
    walker_raise_body(moby, (u8 *)legs, max_lift);
}
