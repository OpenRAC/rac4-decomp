/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/game.h"

extern s32 dnas_finish_decrypt();
extern s32 func_003F7090(s32, s32, s32, s32);
extern s32 func_003F6C80(s32, s32, s32 *);

/* Encrypt blocks from input to output using key and iv. Return zero or -1. */
s32 func_003F7290(s32 input, s32 key, s32 output, s32 iv, s32 blocks)
{
    s32 context;

    if (func_003F6C80(key, iv, &context) != 0 || func_003F7090(context, input, output, blocks) != 0) {
        return -1;
    }
    return dnas_finish_decrypt(context) ? -1 : 0;
}
