/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/levels.h"

extern s32 dnas_init_triple_cbc_decrypt(s32, s32, s32, s32, s32 *);
extern s32 dnas_update_triple_decrypt_menu(s32, s32, s32, s32);
extern s32 dnas_finish_triple_decrypt(s32);

/* Decrypt blocks from input to output with three key parts and iv. Return zero or -1. */
s32 dnas_triple_cbc_decrypt_three_keys(s32 input, s32 first, s32 second, s32 third, s32 output, s32 iv, s32 blocks)
{
    s32 context;

    if (dnas_init_triple_cbc_decrypt(first, second, third, iv, &context) != 0 || dnas_update_triple_decrypt_menu(context, input, output, blocks) != 0) {
        return -1;
    }
    return dnas_finish_triple_decrypt(context) ? -1 : 0;
}
