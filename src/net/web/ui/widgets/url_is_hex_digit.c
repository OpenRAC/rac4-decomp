/* cflags: @ee296 -O2 -G0 -falign-jumps=1 -mno-split-addresses */
#include "common.h"
#include "names/net.h"

s32 is_decimal_digit(s8, s32);

/* Probably tests whether the character is a hexadecimal digit: A to F pass at once, anything
   else is checked with `is_decimal_digit`. */
s32 url_is_hex_digit(s8 ch) {
    s32 temp_a1;
    s32 var_v0;

    temp_a1 = ch < 0x41;
    if ((ch >= 0x47) || (var_v0 = 1, (temp_a1 != 0))) {
        var_v0 = is_decimal_digit(ch, temp_a1) != 0;
    }
    return var_v0;
}
