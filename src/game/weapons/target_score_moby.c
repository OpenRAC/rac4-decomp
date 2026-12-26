/* cflags: -mvu0-use-vf0-vf3 @divpad */
#include "common.h"
#include "vu0.h"
#include "names/game.h"

typedef struct {
    u8 pad0[0x10];
    vu0_q position;
} Moby;

extern f32 math_atan2(f32 x, f32 y);
extern f32 angle_distance(f32 a, f32 b);
extern s32 moby_is_crate(Moby *moby);

/* The distance between two points. */
static inline f32 distance(vu0_q b, vu0_q a) {
    vu0_q saved[2];
    return vu0_read_x(vu0_sqrt(vu0_sum_xyz(vu0_square(vu0_sub_xyz(a, b)), vu0_ones()), saved));
}

/* The distance between two points on the ground. */
static inline f32 flat_distance(vu0_q b, vu0_q a) {
    vu0_q saved[2];
    return vu0_read_x(vu0_sqrt(vu0_sum_xy(vu0_square(vu0_sub_xyz(a, b))), saved));
}

/* The z of a point. */
static inline f32 height_of(const vu0_q *point) {
    return vu0_load_f((const f32 *)point + 2);
}

/* Scores a moby as a target seen from a point (lower is better): distance plus yaw error times
 * distance, plus 8 for some classes. Sets the flag when it is beyond the range or an angle limit. */
f32 target_score_moby(vu0_q *from, Moby *moby, f32 ref_yaw, f32 range, f32 max_yaw, f32 max_elevation, s32 *rejected) {
    f32 dist;
    f32 yaw;
    f32 pitch;
    f32 score;
    *rejected = 0;
    dist = distance(moby->position, *from);
    if (range < dist) {
        *rejected = 1;
    }
    yaw = angle_distance(math_atan2(vec_x(moby->position) - vec_x(*from), vec_y(moby->position) - vec_y(*from)), ref_yaw);
    pitch = angle_distance(math_atan2(flat_distance(moby->position, *from),
                                        height_of(&moby->position) - height_of(from)),
                          0.0f);
    if (0.0f < max_yaw && max_yaw < yaw) {
        *rejected = 1;
    }
    if (0.0f < max_elevation && max_elevation < pitch) {
        *rejected = 1;
    }
    score = dist + yaw * dist;
    if (moby_is_crate(moby)) {
        score += 8.0f;
    }
    return score;
}
