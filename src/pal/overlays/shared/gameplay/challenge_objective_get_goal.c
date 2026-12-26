/* cflags: @ee29 -O2 -G8 */
#include "pal/object_data.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"

extern PalObject *active_challenge_objective;

/* Returns the goal count of the current objective, or -1 when there is none. */
s32 challenge_objective_get_goal(void) {
    if (active_challenge_objective != NULL) {
        return (s32)active_challenge_objective->data[0x6C / sizeof(u32)];
    }
    return -1;
}
