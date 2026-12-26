/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/pal/core.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"

extern s32 dnas_followup_sema;
extern void signal_sema(s32);

/* Signals the follow-up semaphore and returns 0. */
s32 dnas_wake_followup(void) {
    signal_sema(dnas_followup_sema);
    return 0;
}
