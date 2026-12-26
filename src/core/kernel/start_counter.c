/* cflags: @ee29 -O2 -G0 */
/* C adapted from rac3-decomp func_001259F0 (NTSC-U func_001259F0, commit 403f30a9) */
#include "common.h"
#include "names/core.h"

extern s32 disable_interrupts();
extern s32 enable_interrupts();
extern s32 timer_start_locked(s32);
/* Starts a timer counter with interrupts disabled. */
int start_counter(int id) {
    s32 interrupts_were_on = disable_interrupts();
    s32 result = timer_start_locked(id);
    if (interrupts_were_on) {
        enable_interrupts();
    }
    return result;
}
