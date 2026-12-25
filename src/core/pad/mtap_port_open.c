/* cflags: @ee29 -O2 -G0 */
/* C adapted from rac3-decomp func_0012EB40 (NTSC-U func_0012EB40, commit 403f30a9) */
#include "common.h"
#include "names/core.h"

/* The RPC client record is at least 0x28 bytes, not a scalar. */
extern s32 D_001AEE80[0x28 / sizeof(s32)];
extern s32 sce_sif_call_rpc();
extern s32 debug_print_stub();
extern u8 D_001AEEC0[];
extern u8 D_00194FC0[];
/* Sends multitap request 1 (open a port). Returns the server's result, or 0 if the call fails. */
s32 mtap_port_open(void *port) {
    s32 *packet;
    s32 r;
    s32 v;
    *(void **)D_001AEEC0 = port;
    packet = (s32 *)D_001AEEC0;
    if (sce_sif_call_rpc(D_001AEE80, 1, 0, packet, 0x80, packet, 0x80, 0, 0) < 0) {
        debug_print_stub(D_00194FC0);
        return 0;
    }
    return packet[1];
}
