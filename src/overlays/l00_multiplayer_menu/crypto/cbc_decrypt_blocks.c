/* cflags: @ee296 @eeas -O2 -G0 -fno-strict-aliasing */
/* RAC3 reference: OpenRAC/rac3-decomp func_L39_004F5320. */
#include "common.h"
#include "names/levels.h"

typedef struct {
    u32 *initial;
    u32 *chain;
    u32 *scratch;
    u32 blockSize;
} CbcState;

typedef void (*PalRecordBlockMethod)(void *context, u32 *output, const u32 *input);

typedef struct {
    u8 unknown00[8];
    PalRecordBlockMethod encrypt;
    PalRecordBlockMethod decrypt;
} CipherMethods;

/* CBC-decrypts whole blocks: runs the cipher's decrypt method, XORs with the chaining value and
   keeps the ciphertext block as the next one. Ignores a trailing partial block and returns 0. */
s32 cbc_decrypt_blocks(CbcState *state, const CipherMethods *methods, void *schedule, u8 *dst, u32 *dst_length, const u8 *src, u32 length)
{
    u32 block_size = state->blockSize;
    u32 *block = state->scratch;
    u32 wordCount = block_size / 4;
    u32 total = 0;
    u32 byteOffset;
    u32 wordOffset;
    u32 index;

    while (length >= block_size) {
        for (byteOffset = 0, wordOffset = 0; byteOffset < block_size; byteOffset += 8, wordOffset += 2) {
            block[wordOffset] = src[byteOffset] + ((u32)src[byteOffset + 3] << 24)
                            + ((src[byteOffset + 2] << 16) + (src[byteOffset + 1] << 8));
            block[wordOffset + 1] = src[byteOffset + 4] + ((u32)src[byteOffset + 7] << 24)
                                + ((src[byteOffset + 6] << 16) + (src[byteOffset + 5] << 8));
        }
        methods->decrypt(schedule, block, block);
        for (index = 0; index < wordCount; ++index)
            block[index] ^= state->chain[index];
        for (index = 0; index < wordCount; ++index)
            state->chain[index] = ((const u32 *)src)[index];
        for (byteOffset = 0, wordOffset = 0; byteOffset < block_size; byteOffset += 8, wordOffset += 2) {
            dst[byteOffset] = block[wordOffset];
            dst[byteOffset + 1] = block[wordOffset] >> 8;
            dst[byteOffset + 2] = block[wordOffset] >> 16;
            dst[byteOffset + 3] = block[wordOffset] >> 24;
            dst[byteOffset + 4] = block[wordOffset + 1];
            dst[byteOffset + 5] = block[wordOffset + 1] >> 8;
            dst[byteOffset + 6] = block[wordOffset + 1] >> 16;
            dst[byteOffset + 7] = block[wordOffset + 1] >> 24;
        }
        length -= block_size;
        src += block_size;
        dst += block_size;
        total += block_size;
    }
    *dst_length = total;
    return 0;
}
