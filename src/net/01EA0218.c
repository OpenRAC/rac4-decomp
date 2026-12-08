/* cflags: @ee296 -O2 -G0 */
#include "net_configured_address.h"

typedef NetAddressBytes A8;
typedef struct { char _p0[0x84]; s32 f84; } Iface;
extern s32 func_01EA42D8(s32);
extern Iface *D_00167F40;
s32 func_01EA0218(NetConfiguredAddressValue *a) {
    s32 r;
    a->bytes = D_001AF8F8.entries[1].f4.bytes;
    if (func_01EA8BA0(a->value) != 0) {
        r = func_01EA42D8(func_01EA7D48(&a->value.f0));
        if (r != 0) {
            return r;
        }
        D_001AF8F8.entries[1].f4.bytes = a->bytes;
        D_001AF8F8.entries[1].f0 = 2;
        if (D_00167F40 != 0) {
            D_001AF8F8.entries[1].fC = D_00167F40->f84;
        }
    }
    return 0;
}
