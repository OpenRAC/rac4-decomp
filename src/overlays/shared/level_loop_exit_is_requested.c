/* cflags: @ee29 -O2 -G8 */
#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

extern s32 level_loop_exit_requested;
/* Update an observed value and return the computed result. */

/* Returns whether the value at `level_loop_exit_requested` is nonzero. */
s32 level_loop_exit_is_requested(void) {
    return level_loop_exit_requested != 0;
}
