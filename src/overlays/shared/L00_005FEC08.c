#include "common.h"

/* Stores the value through the address when there is one. */
void func_L00_005FEC08(s32 value, long address) {
    s32 *p = (s32 *)(u32)address;

    if (p != 0) {
        *p = value;
    }
}
