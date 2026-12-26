/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct {
    f64 address;
    f64 f8;
} RtDiscoveryEndpoint;
typedef struct {
    s32 is_running;
    void *socket;
    void (*on_address)(f64, s32);
} RtAddressDiscovery;
extern s32 rt_socket_read_endpoint(void *, s32 *, s32, s32);
extern RtAddressDiscovery rt_address_discovery;

/* Reads the waiting address discovery results and hands each one to the registered callback.
   Returns 0, 5 when discovery is not running or the read error. */
/* Drains the pending events of the queue, handing each one to the registered callback. */
s32 rt_discovery_poll(void) {
    RtDiscoveryEndpoint result;
    s32 found;
    s32 extra;
    s32 error;

    extra = 0;
    found = 0;
    if (rt_address_discovery.is_running == 0) {
        return 5;
    }
    do {
        error = rt_socket_read_endpoint(rt_address_discovery.socket, &found, (s32)&result, (s32)&extra);
        if (error != 0) {
            return error;
        }
        if (found == 0) {
            break;
        }
        if (rt_address_discovery.on_address != 0) {
            rt_address_discovery.on_address(result.address, extra);
        }
    } while (found != 0);
    return 0;
}
