/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"

// Returns whether the input is an ASCII alphabetic character.
s32 web_char_is_ascii_letter(u32 x) {
    if (x - 0x41U >= 26U && x - 0x61U >= 26U) return 0;
    return 1;
}
