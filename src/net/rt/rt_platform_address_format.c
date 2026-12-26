/* cflags: @ee296 -O2 -G0 */
#include "net_configured_address.h"
#include "names/net.h"

extern void dme_print_ipv4(u8 *, u32);
// Formats the first word into the supplied buffer and returns zero.
s32 rt_platform_address_format(u8 *buffer, NetAddressWords value) {
    dme_print_ipv4(buffer, value.f0);
    return 0;
}
