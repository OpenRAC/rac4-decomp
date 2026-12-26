#include "common.h"
#include "names/levels.h"
/* Ported from rac3-decomp's func_L39_004D9610 (src/levels/39_multiplayer_menu/L39_004D7740.c, GPL-3.0), the same code in both games. */

s32 dnas_read_error_code(s32, s32);
/* Reads an error reply and returns its length, or -0x6A if it differs from the expected length. */
s32 dnas_read_error_reply(s32 data, s32 expected_length, s32 out) {
    s32 result = dnas_read_error_code(data, out);
    s32 n = result;
    if (result < 0) {
        return result;
    }
    result = expected_length;
    result ^= n;
    result = result ? -0x6A : n;
    return result;
}
