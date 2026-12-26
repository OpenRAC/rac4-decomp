/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "cpu.h"
#include "names/core.h"
#include "names/resident_data.h"

extern s32 sce_cd_sync_s(s32);
extern s32 disable_interrupts(void);
extern s32 enable_interrupts(void);
extern s32 cdvd_user_callback;
extern void *volatile cd_callback_global_pointer; /* volatile: read by the disc callback, from the SIF interrupt */

/* cd_set_callback: Replace the disc completion callback and save its global pointer. Return
 * the previous callback or zero if a command is still busy. */
s32 cd_set_callback(s32 callback) {
    s32 previous;
    s32 restoreInterrupts;

    if (sce_cd_sync_s(1) != 0) {
        return 0;
    }
    restoreInterrupts = disable_interrupts();
    previous = cdvd_user_callback;
    cdvd_user_callback = callback;
    cd_callback_global_pointer = CpuGp();
    if (restoreInterrupts != 0) {
        enable_interrupts();
    }
    return previous;
}
