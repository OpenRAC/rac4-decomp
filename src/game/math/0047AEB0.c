/* cflags: @divpad -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "names/game_data.h"

extern s32 D_0021EE2C;
extern s32 overlay_camera_focus[2];
extern s32 gravity_center_position[2];

/* The distance between two points. */
static __inline__ f32 distance(vu0_q a, vu0_q b) {
    vu0_q saved[2];
    s32 acc;

    return vu0_read_x(vu0_sqrt(vu0_sum_acc(vu0_square(vu0_sub_xyz(a, b)), vu0_ones(), acc), saved));
}

/* The distance of a point from the first place, or 100 minus its distance from the second one. */
f32 func_0047AEB0(vu0_q point) {
    f32 result;

    if (D_0021EE2C == 0) {
        result = distance(point, *(vu0_q *)overlay_camera_focus);
    } else {
        result = 100.0f - distance(point, *(vu0_q *)gravity_center_position);
    }
    return result;
}
