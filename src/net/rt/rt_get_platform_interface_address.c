/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

extern s32 rt_network_started[];
extern s32 rt_interface_ip_address[];
/* Copy the current value if initialized. */
s32 rt_get_platform_interface_address(s32 *p)
{
    if (!rt_network_started[0]) return 5;
    *p = rt_interface_ip_address[0];
    return 0;
}
