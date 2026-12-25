/* cflags: -G0 */
#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

extern s32 dnas_shutting_down;
/* Read or compute the result from the observed global or field values. */

/* Returns whether the exit flag is positive. */
s32 dnas_is_shutting_down(void) {
    return dnas_shutting_down > 0;
}
