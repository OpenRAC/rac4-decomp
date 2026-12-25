/* cflags: @ee296 -O2 -G0 */
#include "net_configured_address.h"
#include "names/net.h"

typedef NetAddressBytes A8;
typedef struct { char _p0[0x84]; s32 f84; } Iface;
extern s32 dme_map_transport_error(s32);
extern Iface *D_00167F40;
/* Returns the local address in out. When it is unset, asks the socket layer for it and caches it
   in the second local endpoint. Returns 0 or the translated error. */
s32 dme_local_address(NetConfiguredAddressValue *out) {
    s32 status;
    out->bytes = D_001AF8F8.entries[1].f4.bytes;
    if (func_01EA8BA0(out->value) != 0) {
        status = dme_map_transport_error(func_01EA7D48(&out->value.f0));
        if (status != 0) {
            return status;
        }
        D_001AF8F8.entries[1].f4.bytes = out->bytes;
        D_001AF8F8.entries[1].f0 = 2;
        if (D_00167F40 != 0) {
            D_001AF8F8.entries[1].fC = D_00167F40->f84;
        }
    }
    return 0;
}
