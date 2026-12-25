/* cflags: @ee29 -O2 -G0 */
/* C adapted from rac3-decomp func_0012E9D8 (NTSC-U func_0012E9D8, commit 403f30a9) */
#include "common.h"
#include "names/core.h"

extern s32 sce_sif_call_rpc();
extern s32 D_001AEE80[];
extern s32 D_001AEEC0[];

/* Sends multitap request 6 with one argument and returns the server's reply, or 0 if the call
   fails. */
s32 func_0013AE98(s32 value) {
    s32 result;
    D_001AEEC0[1] = value;
    result = sce_sif_call_rpc(D_001AEE80, 6, 0, D_001AEEC0, 0x80, D_001AEEC0, 0x80, 0, 0);
    if (result >= 0) {
        return D_001AEEC0[0];
    }
    return 0;
}
