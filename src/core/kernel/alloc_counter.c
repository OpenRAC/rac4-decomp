/* cflags: @ee29 -O2 -G0 */
/* C adapted from rac3-decomp func_001258E8 (NTSC-U func_001258E8, commit 403f30a9) */
#include "common.h"
#include "names/core.h"

extern s32 disable_interrupts();
extern s32 enable_interrupts();
extern s32 func_0012E3F0();
/* Allocates a timer counter with interrupts disabled and returns its id. */
int alloc_counter(void) {
    s32 interrupts_were_on = disable_interrupts();
    s32 id = func_0012E3F0();
    if (interrupts_were_on) {
        enable_interrupts();
    }
    return id;
}
