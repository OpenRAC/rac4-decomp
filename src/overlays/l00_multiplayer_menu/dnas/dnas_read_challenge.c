/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/levels.h"

extern s32 dnas_read_challenge_leading_byte();
extern s32 dnas_read_challenge_body();
extern s32 dnas_get_device_mode();
extern s32 D_00498C68[];

/* Reads a challenge reply, skipping an optional field, and returns its length, or -0x6A if it
   differs from the expected length. */
s32 dnas_read_challenge(s32 data, s32 expected_length) {
    s32 result = dnas_get_device_mode();
    s32 cursor = data;
    s32 length;
    if (result < 0) {
        return result;
    }
    if (result != 0 && (D_00498C68[0] & 1) == 0) {
        cursor = data + dnas_read_challenge_leading_byte(data);
    }
    cursor += dnas_read_challenge_body(cursor);
    length = cursor - data;
    length = (expected_length ^ length) ? -0x6A : length;
    return length;
}
