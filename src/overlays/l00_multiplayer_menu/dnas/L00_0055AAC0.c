/* cflags: @ee296 @eeas -O2 -G0 */
/* Ported from rac3-decomp's func_L39_004D1F30 (src/levels/39_multiplayer_menu/L39_004D1EF8.c, GPL-3.0), the same code in both games. */
#include "common.h"
#include "names/levels.h"

extern s32 func_L00_0055A360(void *, void *, s32 *);
extern s32 func_L00_0055A770(s32, void *, void *, void *);
extern s32 dnas_finish_decrypt_mp(s32);

/* Decrypt blocks from input to output using key and iv. Return zero or -1. */
s32 func_L00_0055AAC0(void *input, void *key, void *output, void *iv, void *blocks)
{
    s32 context;

    if (func_L00_0055A360(key, iv, &context) != 0 || func_L00_0055A770(context, input, output, blocks) != 0) {
        return -1;
    }
    return dnas_finish_decrypt_mp(context) != 0 ? -1 : 0;
}
