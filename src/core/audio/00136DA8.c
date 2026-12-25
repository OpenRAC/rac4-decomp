/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "cpu.h"
#include "names/core.h"

extern s32 sce_cd_sync_s(s32);
extern s32 disable_interrupts(void);
extern s32 enable_interrupts(void);
extern s32 D_001AD5C0;
extern void *volatile D_001AD5C4; /* volatile: read by the disc callback, from the SIF interrupt */

/* cd_set_callback: Replace the disc completion callback and save its global pointer. Return
 * the previous callback or zero if a command is still busy. */
s32 func_00136DA8(s32 callback) {
    s32 previous;
    s32 restoreInterrupts;

    if (sce_cd_sync_s(1) != 0) {
        return 0;
    }
    restoreInterrupts = disable_interrupts();
    previous = D_001AD5C0;
    D_001AD5C0 = callback;
    D_001AD5C4 = CpuGp();
    if (restoreInterrupts != 0) {
        enable_interrupts();
    }
    return previous;
}
