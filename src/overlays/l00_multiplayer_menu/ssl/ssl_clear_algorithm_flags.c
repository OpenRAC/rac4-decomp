/* cflags: -G0 */
#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

extern s32 ssl_algorithm_flags;
/* Update an observed value and return the computed result. */

/* Clears the enabled algorithm flags and returns 1. */
s32 ssl_clear_algorithm_flags(void) {
    ssl_algorithm_flags = 0;
    return 1;
}
