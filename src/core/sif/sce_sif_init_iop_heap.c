/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

/* Adapted from OpenRAC/rac3-decomp 5ba01ef347dc45bc973e5e06170416cf52729c35,
 * src/boot_elf/core/123838.c (func_00123B10). */
typedef struct { u8 pad[0x24]; s32 server; } RpcClient;
extern RpcClient iop_heap_rpc_client;
extern s32 iop_heap_init_status;
/* Binds the IOP heap RPC client (server 0x80000003), retrying until the server exists, and marks
   the heap ready. Returns 0, or -1 if the bind call fails. */
s32 sce_sif_init_iop_heap(void) {
    extern s32 sif_rpc_bind(RpcClient *, s32, s32);
    s32 i;

    while (1) {
        if (sif_rpc_bind(&iop_heap_rpc_client, 0x80000003, 0) < 0) {
            return -1;
        }
        if (iop_heap_rpc_client.server != 0) {
            iop_heap_init_status = 0;
            break;
        }
        i = 0x100000;
        while (--i != -1) {
        }
    }
    return 0;
}
