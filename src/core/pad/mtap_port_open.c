/* cflags: @ee29 -O2 -G0 */
/* C adapted from rac3-decomp func_0012EB40 (NTSC-U func_0012EB40, commit 403f30a9) */
#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

/* The RPC client record is at least 0x28 bytes, not a scalar. */
extern s32 mtap_rpc_client[0x28 / sizeof(s32)];
extern s32 sce_sif_call_rpc();
extern s32 debug_print_stub();
extern u8 mtap_rpc_buffer[];
extern u8 str_sce_mtap_port_open_rpc_error[];
/* Sends multitap request 1 (open a port). Returns the server's result, or 0 if the call fails. */
s32 mtap_port_open(void *port) {
    s32 *packet;
    s32 r;
    s32 v;
    *(void **)mtap_rpc_buffer = port;
    packet = (s32 *)mtap_rpc_buffer;
    if (sce_sif_call_rpc(mtap_rpc_client, 1, 0, packet, 0x80, packet, 0x80, 0, 0) < 0) {
        debug_print_stub(str_sce_mtap_port_open_rpc_error);
        return 0;
    }
    return packet[1];
}
