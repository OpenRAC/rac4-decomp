/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"

extern s32 dnas_followup_sema;
extern void func_00126BC0(s32);

/* Signals the follow-up semaphore and returns 0. */
s32 dnas_wake_followup(void) {
    func_00126BC0(dnas_followup_sema);
    return 0;
}
