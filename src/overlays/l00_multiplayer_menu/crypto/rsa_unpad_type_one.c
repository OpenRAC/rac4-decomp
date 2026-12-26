/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/levels.h"

/* Check the type 1 signature block of length bytes at src against width.
 * Return zero with payload in dst and out_len or 2 on format error. */
s32 rsa_unpad_type_one(u8 *dst, s32 *out_len, u8 *src, s32 length, s32 width) {
    s32 i;
    u8 *cursor;
    u8 *end;

    if (length >= width || length < 10) {
        goto err;
    }
    cursor = src;
    end = src + length;
    if (*cursor != 1) {
        goto err;
    }
    cursor++;
    for (i = 0; i < 8; i++) {
        if (*cursor++ != 0xFF) {
            goto err;
        }
    }
    while (cursor != end && *cursor == 0xFF) {
        cursor++;
    }
    if (cursor == end || *cursor++ != 0) {
        goto err;
    }
    *out_len = end - cursor;
    while (cursor != end) {
        *dst++ = *cursor++;
    }
    return 0;
err:
    return 2;
}
