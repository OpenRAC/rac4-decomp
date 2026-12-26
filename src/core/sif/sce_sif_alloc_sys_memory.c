/* cflags: @ee29 -O2 -G0 */
/* C adapted from rac3-decomp func_00123B98 (NTSC-U func_00123B98, commit 403f30a9) */
#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

extern s32 iop_heap_init_status[];
extern s32 D_001A93C0[];
extern s32 iop_heap_rpc_client[];
extern s32 iop_heap_rpc_reply[];
extern s32 sce_sif_call_rpc();

/* Calls function 4 of the IOP heap server with the arguments reordered as a1, a0, a2, probably
   an IOP system memory allocation. Returns the reply word, or 0 on failure. */
s32 sce_sif_alloc_sys_memory(s32 a0, s32 a1, s32 a2) {
    s32 status;
    if (iop_heap_init_status[0] < 0) {
        return 0;
    }
    D_001A93C0[0] = a1;
    D_001A93C0[1] = a0;
    D_001A93C0[2] = a2;
    status = sce_sif_call_rpc(iop_heap_rpc_client, 4, 0, D_001A93C0, 0xC, iop_heap_rpc_reply, 4, 0, 0);
    if (status >= 0) {
        return iop_heap_rpc_reply[0];
    }
    return 0;
}
