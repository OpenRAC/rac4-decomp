#include "common.h"
#include "names/game.h"

/* Passes the 128-bit point to `multi_launcher_spread_ground_points`, then stores it at offset 0x70 of the object that moby holds at offset 0xAC. */
typedef int u128 __attribute__((mode(TI)));
extern s32 multi_launcher_spread_ground_points(u128, s32, void *, s32);

/* Calls `multi_launcher_spread_ground_points` with the point, the extra argument, the launcher's variables and 6, then
   stores the point at +0x70 of the variables. */
s32 multi_launcher_set_target_points(void *moby, u128 point, s32 arg2) {
    void *pvars;
    s32 result;

    pvars = *(void **)((u8 *)moby + 0xAC);
    result = multi_launcher_spread_ground_points(point, arg2, pvars, 6);
    *(u128 *)((u8 *)pvars + 0x70) = point;
    return result;
}
