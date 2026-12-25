#include "common.h"
#include "names/net.h"

/* Returns whether the character is a decimal digit. */
s32 is_decimal_digit(s32 ch) {
    return (u32) (ch - 0x30) < 0xAU;
}
