#include "common.h"

/* Return 1 when byte +0x460 of +0xAC is 0 and byte +0x20 of arg0 is 0xB, else 0. */
s64 func_L01_004C3DD0(u8 *arg0) {
    u8 *p;
    s64 r;

    p = *(u8 **)(arg0 + 0xAC);
    r = 0;
    if (p[0x460] == 0) {
        s32 t = (arg0[0x20] == 0xB);
        r = t;
    }
    return r;
}
