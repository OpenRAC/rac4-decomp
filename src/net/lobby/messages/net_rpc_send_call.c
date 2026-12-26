/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"

extern s32 net_rpc_sequence_id(u32 arg0);
extern s32 net_rpc_packet_send(void *arg0, void *arg1);

/* Marks the packet as kind 1 with a new sequence id and sends it. */
s32 net_rpc_send_call(void *rpc, void *dest) {
    if (rpc == NULL) {
        return -0x15;
    }
    if (dest == NULL) {
        return -0x15;
    }
    *(s32 *)((u8 *)rpc + 0x34) = net_rpc_sequence_id(-1);
    *(s32 *)((u8 *)rpc + 0x38) = *(s32 *)((u8 *)dest + 0x14);
    *(u8 *)((u8 *)rpc + 0x30) = 1;
    return net_rpc_packet_send(rpc, dest);
}
