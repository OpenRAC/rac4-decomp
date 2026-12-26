/* cflags: @ee29 -O2 -G0 */
/* C adapted from rac3-decomp func_00123C90 (NTSC-U func_00123C90, commit 403f30a9) */
#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

extern s32 sce_sif_call_rpc();
extern s32 iop_heap_init_status[];
extern u8 iop_heap_rpc_client[];
extern s32 iop_heap_rpc_reply[];
/* Calls function 7 of the IOP heap server with no arguments and returns the reply word; returns
   0 when the heap is not initialized and -1 when the call fails. */
u32 sif_query_total_free_memory_size(void) {
    if (iop_heap_init_status[0] < 0) {
        return 0;
    }
    if (sce_sif_call_rpc(iop_heap_rpc_client, 7, 0, 0, 0, iop_heap_rpc_reply, 4, 0, 0) < 0) {
        return 0xFFFFFFFF;
    }
    return iop_heap_rpc_reply[0];
}
