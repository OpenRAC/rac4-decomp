/* cflags: @ee296 @eeas -O2 -G0 */
/* RAC3 reference: OpenRAC/rac3-decomp func_L39_004D5420. */
#include "common.h"
#include "names/core.h"
#include "names/level_00.h"
#include "names/levels.h"

extern u8 dnas_session_l00[];
extern void dnas_finish_operation(s32 mode, s32 closing);
extern s32 poll_sema(s32 semaphore);
extern s32 wait_sema(s32 semaphore);
extern s32 signal_sema(s32 semaphore);

/* Ends the current operation, clears the abort flag under its semaphore and releases it. */
void dnas_reset_after_abort(void)
{
    u8 *state = dnas_session_l00;

    dnas_finish_operation(0, 1);
    poll_sema(*(s32 *)(state + 0x106C4));
    wait_sema(*(s32 *)(state + 0x106C8));
    *(s32 *)(state + 0x106F4) = 0;
    signal_sema(*(s32 *)(state + 0x106C8));
}
