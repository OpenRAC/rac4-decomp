/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

extern s32 mtap_rpc_client[0x28 / sizeof(s32)];
extern s32 sce_sif_call_rpc();
extern s32 debug_print_stub();
extern u8 mtap_rpc_buffer[];
extern u8 str_sce_mtap_port_close_rpc_error[];

/* Stores a in `mtap_rpc_buffer`, calls `sce_sif_call_rpc` (mode 2); returns word 1 on success, else reports and returns 0. */
s32 mtap_port_close(void *a) {
    s32 *p;
    *(void **)mtap_rpc_buffer = a;
    p = (s32 *)mtap_rpc_buffer;
    if (sce_sif_call_rpc(mtap_rpc_client, 2, 0, p, 0x80, p, 0x80, 0, 0) < 0) {
        debug_print_stub(str_sce_mtap_port_close_rpc_error);
        return 0;
    }
    return p[1];
}
