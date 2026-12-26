/* cflags: @ee29 -O2 -G0 */
/* C adapted from rac3-decomp func_00125B68 (NTSC-U func_00125B68, commit 403f30a9) */
#include "common.h"
#include "names/core.h"

int disable_interrupts(void);
int enable_interrupts(void);
extern s32 timer_set_handler_locked();

/* Sets a timer counter's handler with interrupts disabled. */
s32 set_counter_handler(s32 a0, s32 a1, s32 a2, s32 a3) {
    s32 interrupts_were_on;
    s32 result;

    interrupts_were_on = disable_interrupts();
    result = timer_set_handler_locked(a0, a1, a2, a3);
    if (interrupts_were_on) {
        enable_interrupts();
    }
    return result;
}
