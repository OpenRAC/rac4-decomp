/* cflags: @divpad -mvu0-use-vf0-vf4 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"

extern s32 D_0021E878;
extern s32 D_0021E87C;
extern s32 D_00222B60[2];
extern vu0_q collision_hit_point[];
extern s32 coll_test_line(vu0_q *, vu0_q *, s32, void *, s32);
extern vu0_q gravity_move_point(vu0_q, vu0_q, f32);

static __inline__ void put(vu0_q *out, vu0_q value) {
    *out = value;
}

static __inline__ f32 distance(vu0_q a, vu0_q b) {
    vu0_q saved[2];
    s32 acc;

    return vu0_read_x(vu0_sqrt(vu0_sum_acc(vu0_square(vu0_sub_xyz(a, b)), vu0_ones(), acc), saved));
}

/* Returns how far the point is above what lies below it, and gives the point hit (the point itself on a miss). */
f32 point_height_above_surface(vu0_q point, void *ignore, vu0_q *out) {
    vu0_q ray_end;
    vu0_q ray_start;
    vu0_q line_start;
    vu0_q center;
    vu0_q moved;
    f32 reach;
    f32 height;

    if (D_0021E878 == 0) {
        ray_end = point;
        ray_start = point;
        put(&ray_end, vu0_set_z(point, vu0_const_x(0x3C23D70A)));
        ray_start = vu0_add_z(point, vu0_const_x(0x3F000000));
        if (coll_test_line(&ray_start, &ray_end, 2, ignore, 0)) {
            if (out) {
                *out = collision_hit_point[0];
            }
            {
                f32 *hit = (f32 *)collision_hit_point;

                return vec_z(point) - hit[2];
            }
        }
        if (out) {
            *out = point;
        }
        return vec_z(point);
    }
    center = *(vu0_q *)D_00222B60;
    if (D_0021E87C) {
        center = point;
        center = gravity_move_point(point, point, -10.0f);
    }
    moved = gravity_move_point(line_start, point, -0.5f);
    reach = distance(moved, center);
    if (coll_test_line(&line_start, &center, 2, ignore, 0)) {
        if (out) {
            *out = collision_hit_point[0];
        }
        height = distance(moved, collision_hit_point[0]);
        if (reach < distance(collision_hit_point[0], center)) {
            height = -height;
        }
        return height;
    }
    if (out) {
        *out = moved;
    }
    return reach;
}
