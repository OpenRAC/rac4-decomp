/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/pal/levels.h"

extern s32 dnas_cipher_decrypt_mp(s32, s32, s32, s32, s32, s32, s32, s32);

/* Decrypts blocks in place with a 16-byte key: the input buffer is also the output. */
s32 dnas_cipher_decrypt_in_place_mp(s32 data, s32 key, s32 iv, s32 blocks, s32 arg4, s32 arg5, s32 arg6, s32 arg7)
{
    return dnas_cipher_decrypt_mp(data, key, data, iv, blocks, 16, arg6, arg7);
}
