/* cflags: @ee296 -O2 -G0 -falign-jumps=1 */
#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

s32 func_00126BC0(s32);
extern s32 dnas_followup_sema[];

/* Signals the follow-up semaphore and returns 0. */
s32 dnas_wake_followup(void) {
    func_00126BC0(dnas_followup_sema[0]);
    return 0;
}
