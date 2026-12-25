/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/core.h"

/* Stores size in D_1A93C0 and runs `sce_sif_call_rpc` on the D_1A9340 request; returns D_1A9380 on success, else 0. */
extern s32 D_0016473C[];
extern s32 D_1A9340[];
extern s32 D_1A9380[];
extern s32 D_1A93C0[];
extern s32 sce_sif_call_rpc();

/* Asks the IOP heap server to allocate the given number of bytes (function 1). Returns the reply
   word, or 0 if the heap is not initialized or the call fails. */
s32 sce_sif_alloc_iop_heap(s32 size) {
    s32 status;

    if (D_0016473C[0] < 0) {
        return 0;
    }
    D_1A93C0[0] = size;
    status = sce_sif_call_rpc(D_1A9340, 1, 0, D_1A93C0, 4, D_1A9380, 4, 0, 0);
    if (status >= 0) {
        return D_1A9380[0];
    }
    return 0;
}
