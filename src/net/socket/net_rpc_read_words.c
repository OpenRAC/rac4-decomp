/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"

extern s32 net_rpc_call(void *, s32, void *, s32, s32);
/* Runs an RPC command and copies count words following the reply status into dst. Returns the
   status, or -0x21E when the call fails. */
s32 net_rpc_read_words(void *client, s32 *packet, s32 *dst, s32 count, s32 command) {
    s32 i;
    if (net_rpc_call(client, command, packet, 0, count * 4 + 4) < 0) {
        return -0x21E;
    }
    for (i = 0; i < count; i++) {
        dst[i] = packet[i + 1];
    }
    return packet[0];
}
