/* cflags: @ee296 -O2 -G0 */
#include "net_configured_address.h"

typedef NetAddressBytes A8;
typedef struct { char _p0[0x84]; s32 f84; } Iface;
extern Iface *D_00167F40;
s32 func_01EA02C8(NetConfiguredAddressValue *a) {
    a->bytes = D_001AF8F8.entries[0].f4.bytes;
    if (func_01EA8BA0(a->value) != 0) {
        func_01EA0218(a);
        D_001AF8F8.entries[0].f4.bytes = a->bytes;
        D_001AF8F8.entries[0].f0 = 1;
        if (D_00167F40 != 0) {
            D_001AF8F8.entries[0].fC = D_00167F40->f84;
        }
    }
    return 0;
}
