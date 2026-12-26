/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/game.h"

extern s32 dnas_init_three_key_cbc_decrypt(s32, s32, s32, s32, s32 *);
extern s32 dnas_triple_decrypt_update(s32, s32, s32, s32);
extern s32 dnas_triple_decrypt_finish(s32);

/* Encrypt blocks from input to output with three key parts and iv.
 * Return zero or -1. */
s32 dnas_triple_des_cbc_decrypt(s32 input, s32 first, s32 second, s32 third, s32 output, s32 iv, s32 blocks)
{
    s32 context;

    if (dnas_init_three_key_cbc_decrypt(first, second, third, iv, &context) != 0 || dnas_triple_decrypt_update(context, input, output, blocks) != 0) {
        return -1;
    }
    return dnas_triple_decrypt_finish(context) ? -1 : 0;
}
