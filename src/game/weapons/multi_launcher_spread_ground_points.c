/* cflags: @divpad -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/game_data.h"

extern vu0_q coll_hit_point;
extern s32 coll_test_line(vu0_q *, vu0_q *, s32, s32, s32);
extern f32 rand_range_signed(f32, f32);

/* Moves a point. */
static __inline__ void add(vu0_q *point, vu0_q way) {
    *point = vu0_add_xyz(*point, way);
}

/* Seven units along a direction. */
static __inline__ vu0_q far(vu0_q way) {
    return vu0_scale_xyz(way, vu0_const_x(0x40E00000));
}

/* Spreads points over the ground in front of a place, between the walls to its left and right; none when the way is blocked. */
s32 multi_launcher_spread_ground_points(vu0_q place, const vu0_q *axes, vu0_q *points, s32 count) {
    vu0_q from, to;
    vu0_q middle, left, right, reach, step;
    s32 i;

    reach = vu0_const_x(0x40400000);
    from = place;
    place = vu0_add_xyz(place, vu0_scale_xyz(axes[0], reach));
    to = place;
    middle = place;
    if (coll_test_line(&from, &to, 0x82, 0, 0)) {
        return 0;
    }
    from = vu0_add_xyz(middle, vu0_scale_xyz(axes[2], reach));
    to = vu0_sub_xyz(middle, vu0_scale_xyz(axes[2], reach));
    if (coll_test_line(&from, &to, 0x82, 0, 0)) {
        middle = vu0_add_xyz(coll_hit_point, vu0_scale_xyz(axes[2], reach));
    }
    from = middle;
    to = vu0_add_xyz(middle, far(axes[1]));
    if (coll_test_line(&from, &to, 0x82, 0, 0)) {
        left = coll_hit_point;
    } else {
        left = to;
    }
    to = vu0_sub_xyz(middle, far(axes[1]));
    if (coll_test_line(&from, &to, 0x82, 0, 0)) {
        right = coll_hit_point;
    } else {
        right = to;
    }
    step = vu0_scale_xyz(vu0_sub_xyz(right, left), vu0_float_x(1.0f / (f32)(count + 1)));
    middle = left;
    for (i = 0; i < count; i++) {
        middle = vu0_add_xyz(middle, step);
        points[i] = vu0_add_xyz(middle, vu0_scale_xyz(axes[2], vu0_float_x(rand_range_signed(0.0f, 1.0f))));
        add(&points[i], vu0_scale_xyz(axes[1], vu0_float_x(rand_range_signed(0.0f, 0.4f))));
    }
    return 1;
}
