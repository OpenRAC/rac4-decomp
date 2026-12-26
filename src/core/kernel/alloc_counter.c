/* cflags: @ee29 -O2 -G0 */
/* C adapted from rac3-decomp func_001258E8 (NTSC-U func_001258E8, commit 403f30a9) */
#include "common.h"
#include "names/core.h"

extern s32 disable_interrupts();
extern s32 enable_interrupts();
extern s32 timer_allocate_locked();
/* Allocates a timer counter with interrupts disabled and returns its id. */
int alloc_counter(void) {
    s32 interrupts_were_on = disable_interrupts();
    s32 id = timer_allocate_locked();
    if (interrupts_were_on) {
        enable_interrupts();
    }
    return id;
}
