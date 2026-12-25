/* cflags: -G0 */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

extern s32 net_allow_address_rebind;

/* Sets the global flag that lets a connection take a new port during the handshake. */
void net_set_address_rebind(s32 enabled) {
    net_allow_address_rebind = enabled;
}
