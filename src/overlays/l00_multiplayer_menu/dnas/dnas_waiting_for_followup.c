/* cflags: -G0 */
#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

extern s32 dnas_followup_waiters;
/* Read or compute the result from the observed global or field values. */

/* Returns whether any thread is waiting for a follow-up request. */
s32 dnas_waiting_for_followup(void) {
    return dnas_followup_waiters > 0;
}
