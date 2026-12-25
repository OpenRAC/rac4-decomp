/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/levels.h"

extern s32 dnas_cipher_decrypt_mp(s32, s32, s32, s32, s32, s32, s32, s32);

/* Decrypts blocks with a 16-byte key through `dnas_cipher_decrypt_mp`. */
s32 dnas_cipher_decrypt_key16_mp(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7)
{
    return dnas_cipher_decrypt_mp(arg0, arg1, arg2, arg3, arg4, 16, arg6, arg7);
}
