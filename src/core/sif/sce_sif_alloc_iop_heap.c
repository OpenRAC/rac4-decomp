/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

/* Stores size in D_1A93C0 and runs `sce_sif_call_rpc` on the `iop_heap_rpc_client_short` request; returns `iop_heap_rpc_reply_short` on success, else 0. */
extern s32 iop_heap_init_status[];
extern s32 iop_heap_rpc_client_short[];
extern s32 iop_heap_rpc_reply_short[];
extern s32 D_1A93C0[];
extern s32 sce_sif_call_rpc();

/* Asks the IOP heap server to allocate the given number of bytes (function 1). Returns the reply
   word, or 0 if the heap is not initialized or the call fails. */
s32 sce_sif_alloc_iop_heap(s32 size) {
    s32 status;

    if (iop_heap_init_status[0] < 0) {
        return 0;
    }
    D_1A93C0[0] = size;
    status = sce_sif_call_rpc(iop_heap_rpc_client_short, 1, 0, D_1A93C0, 4, iop_heap_rpc_reply_short, 4, 0, 0);
    if (status >= 0) {
        return iop_heap_rpc_reply_short[0];
    }
    return 0;
}
