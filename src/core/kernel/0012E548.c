/* cflags: @ee29 -O2 -G0 */
/* C adapted from rac3-decomp func_001259F0 (NTSC-U func_001259F0, commit 403f30a9) */
#include "common.h"
#include "names/core.h"

extern s32 disable_interrupts();
extern s32 enable_interrupts();
extern s32 func_0012E4A8(s32);
/* Calls func_0012E4A8 on the counter id with interrupts disabled and returns its result. */
int func_0012E548(int id) {
    s32 interrupts_were_on = disable_interrupts();
    s32 result = func_0012E4A8(id);
    if (interrupts_were_on) {
        enable_interrupts();
    }
    return result;
}
