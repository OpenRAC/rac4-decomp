/* cflags: -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/level_01.h"
#include "names/levels.h"

extern vu0_q combat_bot_get_target_position(u8 *);
extern f32 combat_bot_attack_ranges[][2];

/* Test the squared XY distance against the selected inclusive range. */
s32 combat_bot_target_in_attack_range(u8 *self, s32 index) {
    vu0_q distance[1];
    vu0_q point = combat_bot_get_target_position(self);
    vu0_q delta = vu0_sub_xyz(*(vu0_q *)(self + 0x10), point);
    f32 distSquared, lo, hi;
    s32 result = 0;

    distance[0] = vu0_sum_xy(vu0_square(delta));
    distSquared = vu0_read_x(distance[0]);
    lo = combat_bot_attack_ranges[index][0];
    if (lo * lo <= distSquared) {
        hi = combat_bot_attack_ranges[index][1];
        if (distSquared <= hi * hi)
            result = 1;
    }
    return result;
}
