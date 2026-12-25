/* cflags: @ee29 -O2 -G8 */
#include "common.h"
#include "names/level_01.h"
#include "names/levels.h"

extern s32 announcer_moby;
/* Update an observed value and return the computed result. */

/* Forgets the active announcer moby and returns 1. */
s32 announcer_clear(void) {
    announcer_moby = 0;
    return 1;
}
