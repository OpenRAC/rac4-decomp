#include "net_configured_address.h"

/* True when the first word of the eight-byte value passed by value is zero. */
s32 func_01EB4DD0(NetAddressWords arg0) {
    return arg0.f0 == 0;
}
