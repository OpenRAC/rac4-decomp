/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

extern u8 rt_network_rpc_client[];
extern s32 net_dispatch_messages(void *);
// Invokes the worker with the fixed address and returns zero.
s32 rt_dispatch_platform_messages(void) {
    net_dispatch_messages(rt_network_rpc_client);
    return 0;
}
