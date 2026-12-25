/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/game.h"

s32 ber_decode_u16(s32, u16 *);
/* Decodes a 2-byte integer and returns 0x801 unless it equals *expected. */
s32 ber_decode_u16_expect(s32 input, u16 *expected) {
    u16 value;
    s32 r = ber_decode_u16(input, &value);
    if (r != 0) {
        return r;
    }
    return value == *expected ? 0 : 0x801;
}
