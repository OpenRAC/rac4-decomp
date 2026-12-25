/* cflags: @ee29 -O2 -G0 */
/* C adapted from rac3-decomp func_0012EC28 (NTSC-U func_0012EC28, commit 403f30a9) */
#include "common.h"
#include "names/core.h"

extern s32 sce_sif_call_rpc();
extern s32 D_001AEE80[];
extern s32 D_001AEEC0[];
extern u8 D_00195050[];
extern void debug_print_stub();

/* Asks the multitap module for its version (request 5). Returns 0 if the call fails. */
s32 mtap_get_module_version(void) {
    s32 result;
    result = sce_sif_call_rpc(D_001AEE80, 5, 0, D_001AEEC0, 0x80, D_001AEEC0, 0x80, 0, 0);
    if (result < 0) {
        debug_print_stub(D_00195050);
        return 0;
    }
    return D_001AEEC0[0];
}
