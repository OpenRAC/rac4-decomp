/* cflags: @ee296 -O2 -G0 -fno-optimize-sibling-calls */
#include "net_configured_address.h"
#include "names/net.h"
#include "names/resident_data.h"

extern s32 rt_socket_api[];
/* Forward the value to the installed network callback. */
s32 rt_address_is_empty(NetAddressWords value)
{
    s32 *table = (s32 *)rt_socket_api[0];
    return ((NetAddressPredicate)table[0x54 / sizeof(s32)])(value);
}
