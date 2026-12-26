/* cflags: @ee296 -O2 -G0 */
#include "net_configured_address.h"
#include "names/net.h"
#include "names/resident_data.h"

extern s32 rt_network_started[];
extern s32 rt_local_ip_address[];
/* Copy the current value if initialized. */
s32 rt_get_platform_local_address(s32 *p)
{
    if (!rt_network_started[0]) return 5;
    *p = rt_local_ip_address[0];
    return 0;
}
