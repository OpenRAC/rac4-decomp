/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"

extern s32 net_rpc_interface_control(s32, s32, s32, s32, s32, s32, s32, s32);

/* Reads the 16-byte address of an interface (operation 9). Returns the RPC status. */
s32 net_rpc_get_interface_address(s32 client, s32 packet, s32 interface_id, s32 address, s32 arg4, s32 arg5, s32 arg6, s32 arg7)
{
    return net_rpc_interface_control(client, packet, interface_id, 9, address, 16, arg6, arg7);
}
