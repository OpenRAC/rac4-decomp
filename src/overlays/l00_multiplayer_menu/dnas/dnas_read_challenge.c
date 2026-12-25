/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/levels.h"

extern s32 func_L00_004F0420();
extern s32 func_L00_004F0500();
extern s32 func_L00_00509A00();
extern s32 D_00498C68[];

/* Reads a challenge reply, skipping an optional field, and returns its length, or -0x6A if it
   differs from the expected length. */
s32 dnas_read_challenge(s32 data, s32 expected_length) {
    s32 result = func_L00_00509A00();
    s32 cursor = data;
    s32 length;
    if (result < 0) {
        return result;
    }
    if (result != 0 && (D_00498C68[0] & 1) == 0) {
        cursor = data + func_L00_004F0420(data);
    }
    cursor += func_L00_004F0500(cursor);
    length = cursor - data;
    length = (expected_length ^ length) ? -0x6A : length;
    return length;
}
