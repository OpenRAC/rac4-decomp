/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "menu_block_processing.h"
#include "names/pal/levels.h"

extern s32 dnas_cipher_encrypt_in_place_mp(void *data, const void *prefix, const void *suffix, u32 blocks);

/* Process 16-byte blocks in place or into a separate buffer. */
s32 dnas_encrypt_buffer_mp(const u8 *descriptor, u32 length, const void *data, void *output)
{
    if (data == output) {
        dnas_cipher_encrypt_in_place_mp(output, descriptor, descriptor + 0x10, length >> 4);
    } else {
        dnas_cipher_encrypt_key16_mp(data, descriptor, output, descriptor + 0x10, length >> 4);
    }
    return 0;
}
