#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/levels.h"

extern vu0_q gravity_move_point(vu0_q, vu0_q, f32);
extern void moby_get_aim_point(void *, void *, s32);
extern s32 coll_test_line(void *, void *, s32, void *, s32);

/* Returns whether nothing blocks the line from just above the drone to the vehicle's moby. */
s32 repair_drone_can_see_vehicle(u8 *moby, u8 *vehicle) {
    vu0_q target;
    vu0_q res;

    res = gravity_move_point(*(vu0_q *)(moby + 0x10), *(vu0_q *)(moby + 0x10), -0.5f);
    moby_get_aim_point(*(void **)(vehicle + 0x2B0), &target, 0);
    return coll_test_line(&res, &target, 0x1002, *(void **)(vehicle + 0x2B0), 0) == 0;
}
