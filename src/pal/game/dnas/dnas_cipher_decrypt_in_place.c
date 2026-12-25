/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/pal/game.h"

extern s32 dnas_cipher_decrypt(s32, s32, s32, s32, s32, s32, s32, s32);

/* Decrypts a buffer in place with `dnas_cipher_decrypt` and a key size of 16. */
s32 dnas_cipher_decrypt_in_place(s32 buffer, s32 key_data, s32 iv_data, s32 block_count, s32 arg4, s32 arg5, s32 arg6, s32 arg7)
{
    return dnas_cipher_decrypt(buffer, key_data, buffer, iv_data, block_count, 16, arg6, arg7);
}
