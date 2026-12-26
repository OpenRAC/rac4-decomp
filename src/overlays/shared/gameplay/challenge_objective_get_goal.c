/* cflags: @ee29 -O2 -G8 */
/* Ported by hdglifezach/openrac-deadlocked 2c4b3138 (decomp/matched) from our PAL C in src/pal/overlays/shared/gameplay/challenge_objective_get_goal.c, with the US names. */
#include "pal/object_data.h"
#include "names/level_01.h"
#include "names/levels.h"

extern PalObject *active_challenge_objective;

/* Returns the goal count of the current objective, or -1 when there is none. */
s32 challenge_objective_get_goal(void) {
    if (active_challenge_objective != NULL) {
        return (s32)active_challenge_objective->data[0x6C / sizeof(u32)];
    }
    return -1;
}
