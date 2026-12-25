/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"

extern s32 net_rpc_call(void *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4);
extern s32 net_rpc_copy_out(void *arg0, u8 *arg1, s32 arg2, s32 arg3, s32 arg4);
extern s32 net_rpc_copy_name(void *arg0, s32 arg1, s32 arg2, s32 arg3);

/* Sends a name, flags and two option words as RPC command 6 and copies 16 bytes of reply to out;
   flag 0x80 adds a variadic third option. Returns the reply word or a negative error. */
s32 net_rpc_resolve(void *client, s32 *packet, s32 flags, u8 *out, s32 name, s32 option1, s32 option2, ...)
{
    s32 name_size;
    s32 r;

    packet[1] = option1;
    packet[2] = option2;
    packet[3] = 0;
    packet[0] = flags;
    if (flags & 0x80) {
        packet[3] = *(s32 *)((char *)__builtin_next_arg(option2) - 8);
    }
    name_size = net_rpc_copy_name(client, (s32)packet, 5, name);
    if (name_size < 0) {
        return name_size;
    }
    packet[4] = name_size;
    if (net_rpc_call(client, 6, (s32)packet, name_size + 0x14, 0x14) < 0) {
        return -0x21E;
    }
    r = net_rpc_copy_out(client, out, (s32)packet, 1, 0x10);
    if (r >= 0) {
        r = packet[0];
    }
    return r;
}
