/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

extern s32 rt_network_started[];
extern s32 rt_network_rpc_client[];
extern s32 func_01E9D378(void *);

/* Checks global state and returns a status. */
s32 rt_get_platform_status(void)
{
    if (!rt_network_started[0]) {
        return 5;
    }
    return func_01E9D378(rt_network_rpc_client) ? 0xC350 : 0;
}
