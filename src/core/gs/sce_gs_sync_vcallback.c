/* cflags: @ee29 -O2 -G0 */
/* C adapted from rac3-decomp func_0012D4D8 (NTSC-U func_0012D4D8, commit 403f30a9) */
#include "common.h"
#include "names/core.h"

extern void *sce_gs_get_gparam(void);
extern void disable_intc_safe(int n);
extern void remove_intc_handler(int n, int id);
extern s32 add_intc_handler();
extern void enable_intc_safe();
/* Installs or removes (null) the vertical sync callback and returns the previous one. */
s32 sceGsSyncVCallback(s32 callback) {
    u8 *param;
    s32 previous;
    param = sce_gs_get_gparam();
    previous = *(s32 *)(param + 8);
    if (callback == 0) {
        disable_intc_safe(2);
        remove_intc_handler(2, *(s32 *)(param + 0xC));
        *(s32 *)(param + 0xC) = 0;
        *(s32 *)(param + 8) = 0;
    } else {
        if (previous != 0) {
            disable_intc_safe(2);
            remove_intc_handler(2, *(s32 *)(param + 0xC));
        }
        *(s32 *)(param + 8) = callback;
        *(s32 *)(param + 0xC) = add_intc_handler(2, callback, -1);
        enable_intc_safe(2);
    }
    return previous;
}
