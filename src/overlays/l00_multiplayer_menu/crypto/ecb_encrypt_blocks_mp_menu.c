/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/levels.h"

typedef struct {
    void *f0;
    void *f4;
    void (*encrypt)(void *key, u32 *in, u32 *out);
    void (*decrypt)(void *key, u32 *in, u32 *out);
} Cipher;

typedef struct {
    u32 *block;
    u32 size;
} Ecb;

/* Electronic codebook: each block of the input goes through the cipher on its own. */
s32 ecb_encrypt_blocks_mp_menu(Ecb *ecb, Cipher *cipher, void *key, u8 *output, s32 *written, u8 *input, u32 length)
{
    u32 size = ecb->size;
    u32 *block = ecb->block;
    s32 total = 0;
    u32 i;
    u32 j;

    while (length >= size) {
        for (i = 0, j = 0; i < size; i += 8, j += 2) {
            block[j] = input[i] + (input[i + 1] << 8) + (input[i + 2] << 16) + (input[i + 3] << 24);
            block[j + 1] = input[i + 4] + (input[i + 5] << 8) + (input[i + 6] << 16) + (input[i + 7] << 24);
        }
        cipher->encrypt(key, block, block);
        for (i = 0, j = 0; i < size; i += 8, j += 2) {
            output[i] = block[j];
            output[i + 1] = block[j] >> 8;
            output[i + 2] = block[j] >> 16;
            output[i + 3] = block[j] >> 24;
            output[i + 4] = block[j + 1];
            output[i + 5] = block[j + 1] >> 8;
            output[i + 6] = block[j + 1] >> 16;
            output[i + 7] = block[j + 1] >> 24;
        }
        length -= size;
        input += size;
        output += size;
        total += size;
    }
    *written = total;
    return 0;
}
