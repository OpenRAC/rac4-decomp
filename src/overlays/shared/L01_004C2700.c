#include "common.h"

/* Returns 1 when byte 0x460 of the linked +0xAC object is 0 and byte 0x20 is 0x10, else 0. */
s64 func_L01_004C2700(u8 *arg0) {
    s64 r = 0;
    u8 *p = *(u8 **)(arg0 + 0xAC);

    if (p[0x460] == 0) {
        s32 t = (arg0[0x20] == 0x10);
        r = t;
    }
    return r;
}
