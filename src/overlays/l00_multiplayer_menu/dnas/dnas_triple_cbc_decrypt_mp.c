/* cflags: @ee296 @eeas -O2 -G0 */
/* Ported from rac3-decomp's func_L39_004D1DC8 (src/levels/39_multiplayer_menu/L39_004D1C00.c, GPL-3.0), the same code in both games. */
#include "common.h"
#include "names/levels.h"

extern s32 dnas_init_triple_cbc_decrypt_mp(s32, s32, s32, s32, s32 *);
extern s32 dnas_update_triple_decrypt_mp(s32, s32, s32, s32);
extern s32 dnas_finish_decrypt_forward_mp(s32);

/* Decrypt blocks from input to output with three key parts and iv. Return zero or -1. */
s32 dnas_triple_cbc_decrypt_mp(s32 input, s32 first, s32 second, s32 third, s32 output, s32 iv, s32 blocks)
{
    s32 context;

    if (dnas_init_triple_cbc_decrypt_mp(first, second, third, iv, &context) != 0 || dnas_update_triple_decrypt_mp(context, input, output, blocks) != 0) {
        return -1;
    }
    return dnas_finish_decrypt_forward_mp(context) ? -1 : 0;
}
