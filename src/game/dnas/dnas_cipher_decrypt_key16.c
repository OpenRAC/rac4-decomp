/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/game.h"

extern s32 dnas_cipher_decrypt(s32, s32, s32, s32, s32, s32, s32, s32);

/* Calls dnas_cipher_decrypt (`dnas_cipher_decrypt`) with a key size of 16. */
s32 dnas_cipher_decrypt_key16(s32 input, s32 key_data, s32 output, s32 iv_data, s32 block_count, s32 arg5, s32 arg6, s32 arg7)
{
    return dnas_cipher_decrypt(input, key_data, output, iv_data, block_count, 16, arg6, arg7);
}
