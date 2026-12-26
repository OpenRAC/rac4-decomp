/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

extern s32 net_get_clock_ms(u32 *out);
extern s32 dme_poll_transports(s32);
extern s32 dme_expire_pending_requests(void);
extern s32 dme_poll_discovery_probes(s32);
extern s32 dme_finish_delayed_close(void);
extern s32 dme_run_assembly_expiry(void);
extern s32 dme_map_transport_error(s32);
extern void net_server_clock_advance(s32);
extern s32 dme_runtime[];
extern u8 *net_object_context[];
extern s32 dme_room_clock_running[];

// Runs the ready net object's two update hooks, then the net checks that may end the frame.
s32 dme_update_connections(void) {
    u32 buf[4];
    u8 **pp;
    u8 *obj;
    s32 inner;
    s32 status;

    net_get_clock_ms(buf);
    if ((status = dme_poll_transports(1)) != 0) {
        return status;
    }
    if (dme_room_clock_running[0] != 0) {
        net_server_clock_advance(dme_runtime[0] + 0x10);
    }
    pp = &net_object_context[0];
    obj = *pp;
    if (obj != 0) {
        inner = *(s32 *)(obj + 0x138);
        if (inner != 0 && *(s32 *)(inner + 0x454) == 1 && *(s32 *)(inner + 0x460) > *(s32 *)(inner + 0x404) && *(s32 *)(obj + 0x124) != 0) {
            ((void (*)(s32, u8 *))*(s32 *)(obj + 0x98))(inner, obj);
            ((void (*)(void))*(s32 *)(*pp + 0x9C))();
        }
    }
    if ((status = dme_expire_pending_requests()) != 0) {
        return status;
    }
    if ((status = dme_poll_discovery_probes(1)) != 0) {
        return status;
    }
    if (net_object_context[0] != 0 && (status = ((s32 (*)(void))*(s32 *)(net_object_context[0] + 0xA0))()) != 0) {
        return status;
    }
    if ((status = dme_map_transport_error(dme_run_assembly_expiry())) != 0) {
        return status;
    }
    return dme_finish_delayed_close();
}
