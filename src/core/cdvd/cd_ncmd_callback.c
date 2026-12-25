/* cflags: @ee29 -O2 -G0 */
/* C adapted from rac3-decomp func_0012AAE0 (NTSC-U func_0012AAE0, commit 403f30a9) */
#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

extern volatile int D_00165FD4;
extern volatile int cdvd_callback_semaphore;
extern volatile int cdvd_ncmd_semaphore;
extern volatile int cdvd_busy;
extern volatile int D_00166020;
extern volatile int D_00166024;
extern int D_001AD5C0;
extern void func_00126BD0(s32);

/* Completion callback of a disc N command: stores the command number, wakes the waiting
   semaphores and clears the busy flag; command 11 only clears the flags. */
void cd_ncmd_callback(s32 *data) {
    u64 has_callback;

    D_00166020 = data[0];
    D_00166024 = D_00166020;
    if (D_00166020 == 11) {
        D_00166020 = 0;
        cdvd_busy = 0;
        return;
    }
    func_00126BD0(cdvd_ncmd_semaphore);
    has_callback = D_00165FD4;
    if (has_callback != 0 && D_001AD5C0 != 0) {
        func_00126BD0(cdvd_callback_semaphore);
    } else {
        cdvd_busy = 0;
    }
    D_00166020 = 0;
}
