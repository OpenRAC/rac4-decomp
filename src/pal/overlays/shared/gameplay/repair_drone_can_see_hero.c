/* cflags: -O2 -G8 -Wuninitialized */
#include "common.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"
typedef long long s128;
extern s128 gravity_move_point(s128, s128, f32);
extern s32 coll_test_line(s128 *, void *, s32, s32, s32);
/* Returns whether nothing blocks the line from just above the drone to the point at +0xF0 of the
   player. */
s32 repair_drone_can_see_hero(void *moby, void *hero) {
    s128 value = *(s128 *)((u8 *)moby + 0x10);
    s128 result = gravity_move_point(value, value, -0.5f);
    return coll_test_line(&result, (u8 *)hero + 0xF0, 0x1002, 0, 0) == 0;
}
