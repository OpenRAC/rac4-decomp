/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"

extern s32 net_rpc_call(s32, s32, s32 *, s32, s32);
/* Sends two words as RPC command 15 and returns the reply word, or -0x21E when the call fails. */
s32 net_rpc_command_fifteen(s32 client, s32 *packet, s32 first, s32 second) {
    packet[0] = first;
    packet[1] = second;
    if (net_rpc_call(client, 0xF, packet, 8, 4) < 0) {
        return -0x21E;
    }
    return packet[0];
}
