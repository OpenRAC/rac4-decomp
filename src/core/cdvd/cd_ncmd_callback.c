/* cflags: @ee29 -O2 -G0 */
/* C adapted from rac3-decomp func_0012AAE0 (NTSC-U func_0012AAE0, commit 403f30a9) */
#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

extern volatile int D_00165FD4;
extern volatile int cdvd_callback_semaphore;
extern volatile int cdvd_ncmd_semaphore;
extern volatile int cdvd_busy;
extern volatile int cd_running_ncmd;
extern volatile int cd_ncmd_completed_command;
extern int cdvd_user_callback;
extern void interrupt_signal_sema(s32);

/* Completion callback of a disc N command: stores the command number, wakes the waiting
   semaphores and clears the busy flag; command 11 only clears the flags. */
void cd_ncmd_callback(s32 *data) {
    u64 has_callback;

    cd_running_ncmd = data[0];
    cd_ncmd_completed_command = cd_running_ncmd;
    if (cd_running_ncmd == 11) {
        cd_running_ncmd = 0;
        cdvd_busy = 0;
        return;
    }
    interrupt_signal_sema(cdvd_ncmd_semaphore);
    has_callback = D_00165FD4;
    if (has_callback != 0 && cdvd_user_callback != 0) {
        interrupt_signal_sema(cdvd_callback_semaphore);
    } else {
        cdvd_busy = 0;
    }
    cd_running_ncmd = 0;
}
