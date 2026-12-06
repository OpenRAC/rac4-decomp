#include "common.h"

// Recompute the flag bytes of the linked record from the six entries at +0x47C.
void func_L01_004B6EB8(u8 *arg0) {
    u8 *p;
    u8 *a1;
    s32 i;
    u8 one;
    s32 five, compareOne, six, nine;

    p = *(u8 **)(arg0 + 0xAC);
    p[0x610] = 1;
    p[0x60D] = 0;
    p[0x60F] = 0;
    p[0x60C] = 0;
    five = 5;
    compareOne = 1;
    six = 6;
    nine = 9;
    one = 1;
    a1 = p + 0x47C;
    for (i = 0; i < 6; i++) {
        s32 value;

        if (*a1 == 0) {
            goto next;
        }
        value = *a1;
        if (value == five) {
            goto matchFive;
        }
        if (value < 6) {
            if (value == compareOne) {
                p[0x60F] = value;
            }
            goto next;
        }
        if (value != six) {
            if (value == nine) {
                p[0x60C] = one;
            }
        } else {
            p[0x610] = 0;
        }
        goto next;
    matchFive:
        p[0x60D] = one;
    next:
        a1++;
    }
}
