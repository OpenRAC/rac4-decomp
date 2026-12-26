/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/game.h"

extern s32 dnas_finish_decrypt();
extern s32 dnas_decrypt_update(s32, s32, s32, s32);
extern s32 dnas_init_des_cbc_decrypt(s32, s32, s32 *);

/* Decrypt blocks from input to output using key and iv. Return zero or -1. */
s32 dnas_des_cbc_decrypt_uncalled(s32 input, s32 key, s32 output, s32 iv, s32 blocks)
{
    s32 context;

    if (dnas_init_des_cbc_decrypt(key, iv, &context) != 0 || dnas_decrypt_update(context, input, output, blocks) != 0) {
        return -1;
    }
    return dnas_finish_decrypt(context) ? -1 : 0;
}
