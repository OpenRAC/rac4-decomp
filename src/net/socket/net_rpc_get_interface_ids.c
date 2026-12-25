/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"

extern s32 net_rpc_read_words(s32, s32, s32, s32, s32, s32, s32, s32);

/* Requests the interface ids with RPC command 34. Returns the reply status. */
s32 net_rpc_get_interface_ids(s32 client, s32 packet, s32 ids, s32 count, s32 arg4, s32 arg5, s32 arg6, s32 arg7)
{
    return net_rpc_read_words(client, packet, ids, count, 34, arg5, arg6, arg7);
}
