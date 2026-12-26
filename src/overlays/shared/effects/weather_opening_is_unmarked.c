/* cflags: @ee29 -O2 -G8 */
#include "common.h"
#include "names/level_01.h"
#include "names/levels.h"

/* NTSC-U port of matched PAL func_L01_003CD5D0 in
 * src/pal/overlays/shared/effects/weather_opening_is_unmarked.c at OpenRAC 3181de05. */
extern u8 weather_opening_sides[];
extern void *weather_controller_moby;

/* Returns whether the entry for index is unmarked; 0 when there is no manager object. */
s32 weather_opening_is_unmarked(s32 index) {
    if (weather_controller_moby != NULL) {
        return weather_opening_sides[index] == 0;
    }
    return 0;
}
