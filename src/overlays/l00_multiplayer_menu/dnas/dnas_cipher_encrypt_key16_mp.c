/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "menu_block_processing.h"
#include "names/levels.h"

extern s32 dnas_cipher_encrypt_mp(const void *data, const void *prefix, void *output,
                            const void *suffix, u32 blocks, s32 prefix_size);

/* Encrypts blocks with a 16-byte key through dnas_cipher_encrypt_mp. */
s32 dnas_cipher_encrypt_key16_mp(const void *data, const void *prefix, void *output, const void *suffix, u32 blocks)
{
    return dnas_cipher_encrypt_mp(data, prefix, output, suffix, blocks, 16);
}
