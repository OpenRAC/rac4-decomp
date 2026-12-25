/* cflags: @ee296 -O2 -G0 -falign-jumps=1 -mno-split-addresses */
#include "common.h"
#include "names/net.h"

s32 is_decimal_digit(s32);

/* Returns whether the character is a hexadecimal digit. */
s32 is_hex_digit(s32 ch)
{
    if (is_decimal_digit(ch)) {
        return 1;
    }
    if (ch >= 'A' && ch <= 'F') {
        return 1;
    }
    return ch >= 'a' && ch <= 'f';
}
