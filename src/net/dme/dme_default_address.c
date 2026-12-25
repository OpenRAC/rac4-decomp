/* cflags: @ee296 -O2 -G0 */
#include "net_configured_address.h"
#include "names/net.h"

typedef NetAddressBytes A8;
typedef struct { char _p0[0x84]; s32 f84; } Iface;
extern Iface *D_00167F40;
/* Returns the default address in out, filling it from the local address while unset. Returns 0. */
s32 dme_default_address(NetConfiguredAddressValue *out) {
    out->bytes = D_001AF8F8.entries[0].f4.bytes;
    if (func_01EA8BA0(out->value) != 0) {
        dme_local_address(out);
        D_001AF8F8.entries[0].f4.bytes = out->bytes;
        D_001AF8F8.entries[0].f0 = 1;
        if (D_00167F40 != 0) {
            D_001AF8F8.entries[0].fC = D_00167F40->f84;
        }
    }
    return 0;
}
