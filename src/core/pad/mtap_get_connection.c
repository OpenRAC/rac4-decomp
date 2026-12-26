/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

extern s32 sce_sif_call_rpc();
extern s32 debug_print_stub();
extern s32 str_sce_mtap_get_connection_rpc_error[];
extern s32 mtap_rpc_client_short[];
extern u8 mtap_rpc_buffer_short[];

/* Stores arg0 in the RPC buffer, calls `sce_sif_call_rpc` (command 3), returns word 1 of the reply or 0 on error. */
s32 mtap_get_connection(s32 a) {
    s32 *p;
    *(s32 *)mtap_rpc_buffer_short = a;
    p = (s32 *)mtap_rpc_buffer_short;
    if (sce_sif_call_rpc(mtap_rpc_client_short, 3, 0, p, 0x80, p, 0x80, 0, 0) < 0) {
        debug_print_stub(str_sce_mtap_get_connection_rpc_error);
        return 0;
    }
    return p[1];
}
