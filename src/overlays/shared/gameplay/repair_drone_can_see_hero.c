#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/levels.h"

extern vu0_q gravity_move_point(vu0_q, vu0_q, f32);
extern s32 coll_test_line(vu0_q *, void *, s32, s32, s32);

/* Returns whether nothing blocks the line from just above the drone to the point at +0xF0 of the
   player. */
s32 repair_drone_can_see_hero(u8 *moby, u8 *hero) {
    vu0_q q = gravity_move_point(*(vu0_q *)(moby + 0x10), *(vu0_q *)(moby + 0x10), -0.5f);
    return coll_test_line(&q, hero + 0xF0, 0x1002, 0, 0) == 0;
}
