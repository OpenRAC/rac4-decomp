/* cflags: @ee29 -O2 -G0 */
/* C adapted from rac3-decomp func_0012FCE8 (NTSC-U func_0012FCE8, commit 403f30a9) */
#include "common.h"
#include "names/core.h"

extern s32 sce_sif_call_rpc();
extern s32 D_001AF200[];
extern u8 D_001AEFC0[];
/* Asks the pad module for its version (request 0x12). Returns 0 if the call fails. */
s32 pad_get_module_version(void) {
    s32 result;
    D_001AF200[0] = 0x12;
    result = sce_sif_call_rpc(D_001AEFC0, 1, 0, D_001AF200, 0x80, D_001AF200, 0x80, 0, 0);
    if (result < 0) {
        return 0;
    }
    return D_001AF200[3];
}
