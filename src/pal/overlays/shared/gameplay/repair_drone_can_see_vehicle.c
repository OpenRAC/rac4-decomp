/* cflags: -O2 -G8 -Wuninitialized */
#include "common.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"
typedef long long s128;
extern s128 gravity_move_point(s128, s128, f32);
extern void moby_get_aim_point(s32, void *, s32);
extern s32 coll_test_line(s128 *, void *, s32, s32, s32);
/* Returns whether nothing blocks the line from just above the drone to the vehicle's moby. */
s32 repair_drone_can_see_vehicle(void *moby, void *vehicle) {
    s128 sp0;
    s128 value = *(s128 *)((u8 *)moby + 0x10);
    s128 result = gravity_move_point(value, value, -0.5f);
    moby_get_aim_point(*(s32 *)((u8 *)vehicle + 0x2B0), &sp0, 0);
    return coll_test_line(&result, &sp0, 0x1002, *(s32 *)((u8 *)vehicle + 0x2B0), 0) == 0;
}

