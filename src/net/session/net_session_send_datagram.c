#include "common.h"
#include "names/net.h"

typedef struct {
    s32 f0;
    s32 f4;
} NetAddress;

s32 net_endpoint_send_datagram(s32, NetAddress);                       /* extern */

/* Forwards the object's first field and an 8-byte value to `net_endpoint_send_datagram`; 2 if null. */
s32 net_session_send_datagram(s32 *session, NetAddress address) {
    s32 result;

    result = 2;
    if (session != 0) {
        result = net_endpoint_send_datagram(*session, address);
    }
    return result;
}
