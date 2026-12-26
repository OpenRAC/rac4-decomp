/* cflags: @ee29 -O2 -G0 */
/* C adapted from rac3-decomp func_00122A10 (NTSC-U func_00122A10, commit 403f30a9) */
#include "common.h"
#include "names/core.h"

typedef struct { u8 pad[0x10]; s32 flags; u8 pad2[4]; s32 serial; } RpcPacket;
typedef struct { RpcPacket *packet; s32 serial; } RpcClient;
/* Returns 1 while an RPC request is still outstanding: its packet is in use and still carries
   the same sequence number. */
s32 sce_sif_check_stat_rpc(RpcClient *client) {
    RpcPacket *packet = client->packet;
    if (packet == 0 || client->serial != packet->serial || !(packet->flags & 1)) {
        return 0;
    }
    return 1;
}
