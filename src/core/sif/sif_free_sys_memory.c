/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

extern s32 sce_sif_call_rpc();
extern s32 iop_heap_init_status[];
extern s32 iop_heap_rpc_client_short[];
extern s32 iop_heap_rpc_reply_short[];
extern s32 D_1A93C0[];

// Stores arg0 in a global, calls `sce_sif_call_rpc` with two tables, and returns the result word or -1 on failure.
s32 sif_free_sys_memory(s32 arg0) {
    s32 r;

    if (iop_heap_init_status[0] < 0) {
        return 0;
    }
    D_1A93C0[0] = arg0;
    r = sce_sif_call_rpc(iop_heap_rpc_client_short, 2, 0, D_1A93C0, 4, iop_heap_rpc_reply_short, 4, 0, 0);
    if (r < 0) {
        return -1;
    }
    return iop_heap_rpc_reply_short[0];
}
