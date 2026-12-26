/* cflags: @ee296 -O2 -G0 */
#include "net_configured_address.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef NetAddressBytes A8;
typedef struct { char _p0[0x84]; s32 port; } PeerTransportApi;
extern PeerTransportApi *D_00167F40;
/* Returns the default address in out, filling it from the local address while unset. Returns 0. */
s32 dme_default_address(NetConfiguredAddressValue *out) {
    out->bytes = dme_address_records.entries[0].f4.bytes;
    if (rt_address_is_empty(out->value) != 0) {
        dme_local_address(out);
        dme_address_records.entries[0].f4.bytes = out->bytes;
        dme_address_records.entries[0].f0 = 1;
        if (D_00167F40 != 0) {
            dme_address_records.entries[0].fC = D_00167F40->port;
        }
    }
    return 0;
}
