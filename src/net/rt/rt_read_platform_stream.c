/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

extern s32 net_socket_copy_stream_data();
extern s32 rt_network_started[];
extern s32 rt_network_rpc_client_short[];
extern s32 rt_network_rpc_packet_short[];

/* Reads up to size bytes (at most 0x1000) from the stream socket `socket` into buffer and stores the count
   in *out_count. Returns 0, 0xC356 when flag 4 is reported, or an error code. */
s32 rt_read_platform_stream(s32 socket, s32 buffer, u32 size, s32 *out_count)
{
    s32 flags;
    s32 result;
    s32 error;
    u32 length;

    flags = 0;
    if (!rt_network_started[0]) return 5;
    if (socket < 0) return 2;
    length = 0x1000;
    if (size <= 0x1000) length = size;
    result = net_socket_copy_stream_data(rt_network_rpc_client_short, rt_network_rpc_packet_short, socket, buffer, length, &flags, 2);
    if (result < 0) {
        error = 0xC350;
        if (flags & 4) error = 0xC356;
        return error;
    }
    if (flags & 4) {
        *out_count = result & 0xFFFF;
        return 0xC356;
    }
    *out_count = result;
    return 0;
}
