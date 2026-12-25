/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/pal/levels.h"

extern s32 dnas_cipher_encrypt_mp(const void *input, const void *key, void *output,
                             const void *parameters, s32 blockCount, s32 keyLength);

/* Encrypts blocks in place with a 16-byte key: the input buffer is also the output. */
s32 dnas_cipher_encrypt_in_place_mp(void *buffer, const void *key, const void *parameters, s32 blockCount)
{
    return dnas_cipher_encrypt_mp(buffer, key, buffer, parameters, blockCount, 16);
}
