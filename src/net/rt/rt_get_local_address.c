#include "net_configured_address.h"
#include "names/net.h"
#include "names/resident_data.h"

extern s32 rt_socket_api_view[];

/* Reads the current address word through the installed callback. */
s32 rt_get_local_address(s32 *out)
{
    s32 *table = (s32 *)rt_socket_api_view[0];
    return ((NetAddressWordReader)table[0x34 / sizeof(s32)])(out);
}
