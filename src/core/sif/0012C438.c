/* cflags: @ee29 -O2 -G0 */
/* C adapted from rac3-decomp func_00123C90 (NTSC-U func_00123C90, commit 403f30a9) */
#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

extern s32 sce_sif_call_rpc();
extern s32 D_0016473C[];
extern u8 iop_heap_rpc_client[];
extern s32 D_001A9380[];
/* Calls function 7 of the IOP heap server with no arguments and returns the reply word; returns
   0 when the heap is not initialized and -1 when the call fails. */
u32 func_0012C438(void) {
    if (D_0016473C[0] < 0) {
        return 0;
    }
    if (sce_sif_call_rpc(iop_heap_rpc_client, 7, 0, 0, 0, D_001A9380, 4, 0, 0) < 0) {
        return 0xFFFFFFFF;
    }
    return D_001A9380[0];
}
