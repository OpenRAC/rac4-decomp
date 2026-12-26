/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/pal/game.h"

typedef struct {
    void *f0;
    void *f4;
    void (*encrypt)(void *key, u32 *in, u32 *out);
    void (*decrypt)(void *key, u32 *in, u32 *out);
} CipherMethods;

typedef struct {
    u32 *scratch;
    u32 block_size;
} EcbState;

/* ECB-decrypts whole blocks through the cipher's decrypt method and stores the number of bytes
   written. Ignores a trailing partial block and returns 0. */
s32 ecb_decrypt_blocks_resident(EcbState *state, CipherMethods *cipher, void *schedule, u8 *dst, s32 *dst_length, u8 *src, u32 src_length)
{
    u32 size = state->block_size;
    u32 *block = state->scratch;
    s32 total = 0;
    u32 i;
    u32 j;

    while (src_length >= size) {
        for (i = 0, j = 0; i < size; i += 8, j += 2) {
            block[j] = src[i] + (src[i + 1] << 8) + (src[i + 2] << 16) + (src[i + 3] << 24);
            block[j + 1] = src[i + 4] + (src[i + 5] << 8) + (src[i + 6] << 16) + (src[i + 7] << 24);
        }
        cipher->decrypt(schedule, block, block);
        for (i = 0, j = 0; i < size; i += 8, j += 2) {
            dst[i] = block[j];
            dst[i + 1] = block[j] >> 8;
            dst[i + 2] = block[j] >> 16;
            dst[i + 3] = block[j] >> 24;
            dst[i + 4] = block[j + 1];
            dst[i + 5] = block[j + 1] >> 8;
            dst[i + 6] = block[j + 1] >> 16;
            dst[i + 7] = block[j + 1] >> 24;
        }
        src_length -= size;
        src += size;
        dst += size;
        total += size;
    }
    *dst_length = total;
    return 0;
}
