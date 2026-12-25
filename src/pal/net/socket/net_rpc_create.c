/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"
#include "names/pal/net.h"

extern s32 net_rpc_copy_in(s32, s32 *, s32, s32, s32);
extern s32 net_rpc_call(s32, s32, s32 *, s32, s32);

/* Sends 64 bytes of settings as RPC command 1. Returns the non-zero handle from the reply,
   -0x21C for a zero handle, or a negative error. */
s32 net_rpc_create(s32 client, s32 *packet, s32 settings) {
    s32 r = net_rpc_copy_in(client, packet, 1, settings, 0x40);
    s32 handle;

    if (r < 0) {
        return r;
    }
    if (net_rpc_call(client, 1, packet, 0x44, 4) < 0) {
        return -0x21E;
    }
    handle = *packet;
    return handle != 0 ? handle : -0x21C;
}
