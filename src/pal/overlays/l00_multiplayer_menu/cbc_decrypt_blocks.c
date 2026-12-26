/* cflags: @ee296 @eeas -O2 -G0 -fno-strict-aliasing */
/* RAC3 reference: OpenRAC/rac3-decomp func_L39_004F5320. */
#include "common.h"
#include "names/pal/levels.h"

typedef struct {
    u32 *initial;
    u32 *chain;
    u32 *scratch;
    u32 blockSize;
} PalRecordBlockBuffer;

typedef void (*PalRecordBlockMethod)(void *context, u32 *output, const u32 *input);

typedef struct {
    u8 unknown00[8];
    PalRecordBlockMethod write;
    PalRecordBlockMethod read;
} PalRecordBlockMethods;

s32 cbc_decrypt_blocks(PalRecordBlockBuffer *state, const PalRecordBlockMethods *methods, void *context, u8 *output, u32 *processed, const u8 *input, u32 length)
{
    u32 size = state->blockSize;
    u32 *words = state->scratch;
    u32 wordCount = size / 4;
    u32 count = 0;
    u32 byteOffset;
    u32 wordOffset;
    u32 index;

    while (length >= size) {
        for (byteOffset = 0, wordOffset = 0; byteOffset < size; byteOffset += 8, wordOffset += 2) {
            words[wordOffset] = input[byteOffset] + ((u32)input[byteOffset + 3] << 24)
                            + ((input[byteOffset + 2] << 16) + (input[byteOffset + 1] << 8));
            words[wordOffset + 1] = input[byteOffset + 4] + ((u32)input[byteOffset + 7] << 24)
                                + ((input[byteOffset + 6] << 16) + (input[byteOffset + 5] << 8));
        }
        methods->read(context, words, words);
        for (index = 0; index < wordCount; ++index)
            words[index] ^= state->chain[index];
        for (index = 0; index < wordCount; ++index)
            state->chain[index] = ((const u32 *)input)[index];
        for (byteOffset = 0, wordOffset = 0; byteOffset < size; byteOffset += 8, wordOffset += 2) {
            output[byteOffset] = words[wordOffset];
            output[byteOffset + 1] = words[wordOffset] >> 8;
            output[byteOffset + 2] = words[wordOffset] >> 16;
            output[byteOffset + 3] = words[wordOffset] >> 24;
            output[byteOffset + 4] = words[wordOffset + 1];
            output[byteOffset + 5] = words[wordOffset + 1] >> 8;
            output[byteOffset + 6] = words[wordOffset + 1] >> 16;
            output[byteOffset + 7] = words[wordOffset + 1] >> 24;
        }
        length -= size;
        input += size;
        output += size;
        count += size;
    }
    *processed = count;
    return 0;
}
