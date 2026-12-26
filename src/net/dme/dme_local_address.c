/* cflags: @ee296 -O2 -G0 */
#include "net_configured_address.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef NetAddressBytes A8;
typedef struct { char _p0[0x84]; s32 port; } PeerTransportApi;
extern s32 dme_map_transport_error(s32);
extern PeerTransportApi *D_00167F40;
/* Returns the local address in out. When it is unset, asks the socket layer for it and caches it
   in the second local endpoint. Returns 0 or the translated error. */
s32 dme_local_address(NetConfiguredAddressValue *out) {
    s32 status;
    out->bytes = dme_address_records.entries[1].f4.bytes;
    if (rt_address_is_empty(out->value) != 0) {
        status = dme_map_transport_error(rt_get_local_address(&out->value.f0));
        if (status != 0) {
            return status;
        }
        dme_address_records.entries[1].f4.bytes = out->bytes;
        dme_address_records.entries[1].f0 = 2;
        if (D_00167F40 != 0) {
            dme_address_records.entries[1].fC = D_00167F40->port;
        }
    }
    return 0;
}
