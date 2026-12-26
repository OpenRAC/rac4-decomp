/* cflags: -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_04.h"
#include "names/levels.h"

extern vu0_q coll_hit_point;
extern s32 coll_test_line(vu0_q *, vu0_q *, s32, s32, s32);

/* Drops a position onto the ground within 10 units, or 10 units down when nothing is hit. */
void position_drop_to_ground(s32 skip, vu0_q *position) {
    vu0_q from, to;

    from = *position;
    to = from;
    from = vu0_add_z(from, vu0_const_x(0x41200000));
    to = vu0_sub_z(to, vu0_const_x(0x41200000));
    if (coll_test_line(&from, &to, 4, skip, 0)) {
        *position = coll_hit_point;
    } else {
        *position = to;
    }
}
