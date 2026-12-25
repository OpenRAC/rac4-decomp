/* cflags: @ee296 -O2 -G0 */
#include "net_configured_address.h"
#include "names/resident_data.h"

extern s32 rt_network_started[];
extern s32 D_00169500[];
/* Copy the current value if initialized. */
s32 func_01EB5A28(s32 *p)
{
    if (!rt_network_started[0]) return 5;
    *p = D_00169500[0];
    return 0;
}
