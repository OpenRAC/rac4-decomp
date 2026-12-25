/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/levels.h"

/* C adapted from rac3-decomp func_L39_004E43F0 */

/* Strips type 2 padding (the block starts at the 2) and copies the bytes after the zero
   separator. Returns 2 if the block is malformed. */
s32 rsa_unpad_type_two(u8 *out, s32 *out_len, u8 *block, s32 block_len, s32 modulus_len) {
    s32 i;
    u8 *p;
    u8 *end;

    if (block_len >= modulus_len || block_len < 10) {
        goto err;
    }
    p = block;
    end = block + block_len;
    if (*p != 2) {
        goto err;
    }
    for (i = 1; i < block_len; i++) {
        if (p[i] == 0) {
            break;
        }
    }
    if (i < 9 || i == block_len) {
        goto err;
    }
    p = &block[i + 1];
    *out_len = end - p;
    while (p != end) {
        *out++ = *p++;
    }
    return 0;
err:
    return 2;
}
