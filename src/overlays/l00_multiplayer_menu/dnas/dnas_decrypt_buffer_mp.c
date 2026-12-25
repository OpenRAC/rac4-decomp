/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/levels.h"

extern s32 dnas_cipher_decrypt_in_place_mp(void *data, const void *prefix, const void *suffix, u32 blocks);
extern s32 dnas_cipher_decrypt_key16_mp(const void *data, const void *prefix, void *output, const void *suffix, u32 blocks);

/* Decrypts length bytes with the 16-byte key and the IV in the descriptor, in place when data
   and output are the same. Returns 0. */
s32 dnas_decrypt_buffer_mp(const u8 *descriptor, u32 length, const void *data, void *output)
{
    if (data == output) {
        dnas_cipher_decrypt_in_place_mp(output, descriptor, descriptor + 0x10, length >> 4);
    } else {
        dnas_cipher_decrypt_key16_mp(data, descriptor, output, descriptor + 0x10, length >> 4);
    }
    return 0;
}
