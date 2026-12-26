/* cflags: @ee29 -O2 -G0 */
/* C adapted from rac3-decomp func_001259F0 (NTSC-U func_001259F0, commit 403f30a9) */
#include "common.h"
#include "names/core.h"

extern s32 disable_interrupts();
extern s32 enable_interrupts();
extern s32 timer_release_locked(s32);
/* Calls `timer_release_locked` on the counter id with interrupts disabled and returns its result. */
int timer_release(int id) {
    s32 interrupts_were_on = disable_interrupts();
    s32 result = timer_release_locked(id);
    if (interrupts_were_on) {
        enable_interrupts();
    }
    return result;
}
