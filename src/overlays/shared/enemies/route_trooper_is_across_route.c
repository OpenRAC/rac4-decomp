#include "common.h"
#include "names/level_01.h"
#include "names/levels.h"

typedef int u128 __attribute__((mode(TI)));
extern s32 func_005BCA78(u16);
extern u128 func_L01_004B3898(void *);
extern s32 path_crossing_count_is_even(u128 *records, u128 vec_a, u128 vec_b);
extern s32 level_splines_short[];

/* Returns 1 when `path_crossing_count_is_even` returns 0 for the spline picked by the id at vars+0x3DC, the
   trooper's position and its target position. */
s32 route_trooper_is_across_route(u8 *moby) {
    s32 *spline;
    s32 *splines;
    u128 position;
    u128 target_position;

    splines = level_splines_short;
    spline = splines + func_005BCA78(*(u16 *)(*(u8 **)(moby + 0xAC) + 0x3DC));
    position = *(u128 *)(moby + 0x10);
    target_position = func_L01_004B3898(moby);
    return (path_crossing_count_is_even((u128 *)*spline, position, target_position) ^ 1) & 0xFF;
}
