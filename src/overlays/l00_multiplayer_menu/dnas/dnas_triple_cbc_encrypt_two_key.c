/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/levels.h"

s32 dnas_triple_cbc_encrypt(s32, s32, s32, s32, s32, s32, s32);

/* Encrypt blocks from input to output with iv, reusing the first key
 * part as the third. Return zero or -1. */
s32 dnas_triple_cbc_encrypt_two_key(s32 input, s32 first, s32 second, s32 output, s32 iv, s32 blocks) {
    return dnas_triple_cbc_encrypt(input, first, second, first, output, iv, blocks);
}
