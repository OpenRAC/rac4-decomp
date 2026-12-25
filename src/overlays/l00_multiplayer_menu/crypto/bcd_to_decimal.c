/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/levels.h"

/* Converts one packed BCD byte to its value. */
s32 bcd_to_decimal(u8 *bcd) {
    u8 value;

    value = *bcd;
    return ((value >> 4) * 0xA) + (value & 0xF);
}
