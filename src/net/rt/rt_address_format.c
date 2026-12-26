/* cflags: @ee296 -O2 -G0 -fno-optimize-sibling-calls */
#include "net_configured_address.h"
#include "names/net.h"
#include "names/resident_data.h"

extern s32 rt_socket_api[];
/* Forward the value to the installed network callback. */
s32 rt_address_format(u8 *out, NetAddressWords value)
{
    s32 *table = (s32 *)rt_socket_api[0];
    return ((NetAddressFormatter)table[0x60 / sizeof(s32)])(out, value);
}
