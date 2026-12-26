/* cflags: -G0 */
#include "common.h"
#include "names/core.h"

typedef struct {
    u8 pad[0x10];
    u32 flags;
    u8 pad2[4];
    s32 f18;
} SifRpcPacket;

/* Marks an RPC packet free. */
void sif_rpc_free_packet(SifRpcPacket *packet) {
    packet->f18 = 0;
    packet->flags &= ~1;
}
