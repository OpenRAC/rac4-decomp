/* cflags: @ee296 @eeas -O2 -G0 */
/* Ported from rac3-decomp's func_L39_004D1F30 (src/levels/39_multiplayer_menu/L39_004D1EF8.c, GPL-3.0), the same code in both games. */
#include "common.h"
#include "names/levels.h"

extern s32 dnas_init_cbc_decrypt_mp(void *, void *, s32 *);
extern s32 dnas_decrypt_blocks_mp(s32, void *, void *, void *);
extern s32 dnas_finish_decrypt_mp(s32);

/* Decrypt blocks from input to output using key and iv. Return zero or -1. */
s32 dnas_cbc_decrypt_record_mp(void *input, void *key, void *output, void *iv, void *blocks)
{
    s32 context;

    if (dnas_init_cbc_decrypt_mp(key, iv, &context) != 0 || dnas_decrypt_blocks_mp(context, input, output, blocks) != 0) {
        return -1;
    }
    return dnas_finish_decrypt_mp(context) != 0 ? -1 : 0;
}
