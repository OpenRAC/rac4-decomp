/* cflags: @stackargs -mvu0-use-vf0-vf3 @divpad */
#include "common.h"
#include "vu0.h"
#include "vu0_fixed.h"
#include "stack_args.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) Vec;

typedef struct {
    vu0_q center;
    u8 *spline;
    s32 kind;
    s32 off;
    s32 pad;
} Rail;

extern Rail *grind_rails;
extern s32 grind_rail_count;
extern s32 path_project_point(u8 *, vu0_q *, vu0_q *, s32 *, f32 *, s32, f32, f32, f32);
extern s32 coll_test_line(void *, void *, s32, s32, s32);

/* The length of d. The sum and the root go to saved. */
static __inline__ f32 length_xyz(vu0_q d, vu0_q *saved) {
    vu0_q ones = vu0_ones();
    s32 acc;

    return vu0_read_x(vu0_sqrt_r(vu0_sum_acc(vu0_mul(d, d), ones, acc), saved));
}

/* The length of d in the x-y plane. */
static __inline__ f32 length_xy(vu0_q d, vu0_q *saved) {
    return vu0_read_x(vu0_sqrt_r(vu0_sum_xy(vu0_mul(d, d)), saved));
}

/* Is a place at that distance from the rail's center outside the rail's sphere? */
static __inline__ s32 is_outside(f32 distance, const Rail *rail) {
    return distance > vu0_lane_w(rail->center);
}

static __inline__ void raise(vu0_q *v, vu0_q z) {
    *v = vu0_add_z(*v, z);
}

static __inline__ void lower(vu0_q *v, vu0_q z) {
    *v = vu0_sub_z(*v, z);
}

s32 hero_find_rail(u8 *hero, vu0_q from, s32 *out_spline, vu0_q *out_point, s32 *out_segment, f32 *out_t, s32 *out_kind, s32 ignored, s32 required, s32 no_probe) STACK_ARGS;

/* Finds the first rail within reach of from, and gives its spline, the point on it, the segment, the place in the segment
 * and its kind. Leaves out the rail ignored, takes only the rail required if there is one, and asks for a free line
 * through the point unless no_probe is set. Returns 0 if there is none. */
s32 hero_find_rail(u8 *hero, vu0_q from, s32 *out_spline, vu0_q *out_point, s32 *out_segment, f32 *out_t, s32 *out_kind, s32 ignored, s32 required, s32 no_probe) {
    vu0_q saved[2];
    vu0_q gap;
    s32 segment;
    f32 t;
    vu0_q top, bottom;
    s32 i;

    for (i = 0; i < grind_rail_count; i++) {
        f32 horizontal, vertical, distance, height;
        f32 away;
        u8 outside;
        s32 is_free;
        Rail *rail = (Rail *)(i * sizeof(Rail) + (u32)grind_rails);

        if (rail->off) {
            continue;
        }
        if (ignored && (s32)rail->spline == ignored) {
            continue;
        }
        if (required && (s32)rail->spline != required) {
            continue;
        }
        if (*(s32 *)rail->spline == 0) {
            continue;
        }
        away = length_xyz(vu0_sub_xyz(rail->center, from), saved);
        rail = (Rail *)(i * sizeof(Rail) + (u32)grind_rails);
        outside = is_outside(away, rail);
        if (outside) {
            continue;
        }
        if (!path_project_point(rail->spline, &from, out_point, &segment, &t, rail->kind, 12.0f, 10.0f, 0.0f)) {
            continue;
        }
        horizontal = 0.9f;
        vertical = 1.5f;
        if (*(u32 *)(hero + 0x25D4) < 2) {
            horizontal = 0.3f;
        }
        if (*(s16 *)(hero + 0x400) != 0) {
            horizontal += 0.5f;
            vertical = 10.0f;
        }
        is_free = 1;
        if (!no_probe) {
            top = *out_point;
            bottom = *out_point;
            raise(&top, vu0_lit_x(0.25f));
            lower(&bottom, vu0_lit_x(1.0f));
            if (coll_test_line(&top, &bottom, 2, 0, 0) == 0) {
                is_free = 0;
            }
        }
        gap = vu0_sub_xyz(from, *out_point);
        distance = length_xy(gap, saved);
        height = fabs_asm(vu0_lane_z(from) - vu0_lane_z(*out_point));
        if (distance < horizontal && height < vertical && is_free) {
            *out_spline = (s32)grind_rails[i].spline;
            *out_segment = segment;
            *out_t = t;
            *out_kind = grind_rails[i].kind;
            return 1;
        }
    }
    return 0;
}
