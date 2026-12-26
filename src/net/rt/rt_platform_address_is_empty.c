#include "net_configured_address.h"
#include "names/net.h"

/* True when the first word of the eight-byte value passed by value is zero. */
s32 rt_platform_address_is_empty(NetAddressWords arg0) {
    return arg0.f0 == 0;
}
