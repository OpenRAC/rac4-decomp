/* cflags: @ee296 -O2 -G0 */
#include "common.h"

/* Finds a set bit at or after the stored position, retaining the native end marker. */
s32 func_01ED8528__pal(u8 *p) {
    u16 bit;
    u32 mask;
    u32 shifted;

    if (p == 0) return 0xFFFF;
    bit = *(u16 *)(p + 0x10);
    mask = *(u32 *)(p + 0xC);
    while (bit < 0x20) {
        shifted = mask >> bit;
        if (shifted & 1) {
            *(u16 *)(p + 0x10) = bit;
            return bit;
        }
        if (shifted == 0) return 0xFFFF;
        bit++;
    }
    *(u16 *)(p + 0x10) = 0xFFFF;
    return 0xFFFF;
}
