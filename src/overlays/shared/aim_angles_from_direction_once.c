/* cflags: @divpad -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/levels.h"

extern f32 math_atan2(f32, f32);

/* Returns the length of a vector in x and y. */
static __inline__ f32 length_xy(vu0_q v) {
    vu0_q saved[2];

    return vu0_read_x(vu0_sqrt(vu0_sum_xy(vu0_square(v)), saved));
}

/* Sets the pitch and yaw of the object from its direction at 0xF0, once. */
void aim_angles_from_direction_once(u8 *object) {
    if (!(*(u16 *)(object + 0xE0) & 2)) {
        *(u16 *)(object + 0xE0) |= 2;
        *(f32 *)(object + 0x60) = -math_atan2(length_xy(*(vu0_q *)(object + 0xF0)),
                                                 vu0_lane_z(*(vu0_q *)(object + 0xF0)));
        *(f32 *)(object + 0x40) = math_atan2(vec_x(*(vu0_q *)(object + 0xF0)), vec_y(*(vu0_q *)(object + 0xF0)));
    }
}
