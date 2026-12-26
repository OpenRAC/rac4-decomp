/* cflags: -mvu0-use-vf0-vf3 */
#include "vu0.h"
#include "names/pal/levels.h"

extern void path_find_nearest_piece(u8 *, s32, u8 *);

/* Gets a point from `path_find_nearest_piece` for a given point and keeps it as the best one when its
   squared distance is below `best_distance_sq`, updating both outputs. */
void keep_nearer_point(s32 arg0, vu0_q from, u8 *best_point, u8 *best_distance_sq) {
    u8 scratch[0x30] __attribute__((aligned(16)));
    vu0_q point;
    f32 best;
    vu0_q vec3;
    vu0_q vec4;
    f32 distance_sq;

    *(vu0_q *)(scratch + 0x20) = from;
    path_find_nearest_piece((scratch + 0x10), arg0, (scratch + 0x20));
    point = *(vu0_q *)(scratch + 0x10);
    best = *(f32 *)(best_distance_sq);
    vec3 = vu0_sub_xyz(point, *(vu0_q *)(scratch + 0x20));
    vec4 = vu0_dot_xyz(vec3, vec3);
    distance_sq = vu0_read_x(vec4);
    *(vu0_q *)(scratch) = vec4;
    if ((distance_sq < best) != 0) {
        *(f32 *)(best_distance_sq) = distance_sq;
        *(vu0_q *)(best_point) = point;
    }
}
