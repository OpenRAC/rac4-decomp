/* cflags: @ee296 -O2 -G0 -fno-strict-aliasing */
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
    u8 pad00[8];
    PalRecordBlockMethod write;
    PalRecordBlockMethod read;
} PalRecordBlockMethods;

static inline u32 readWord(const u8 *src)
{
    return (u32)src[0] + ((u32)src[2] << 16)
         + (((u32)src[3] << 24) + ((u32)src[1] << 8));
}

s32 cbc_encrypt_blocks(PalRecordBlockBuffer *state, const PalRecordBlockMethods *methods, void *context, u8 *output, u32 *processed, const u8 *input, u32 length)
{
    u32 count = 0;
    u32 size = state->blockSize;
    u32 wordCount = size >> 2;
    u32 *words = state->scratch;

    while (length >= size) {
        u32 offset;
        u32 index;

        offset = 0;
        if (size) {
            u32 *word = words;
            const u8 *in = input;
            do {
                word[0] = readWord(in);
                word[1] = (u32)in[4] + ((u32)in[6] << 16)
                        + (((u32)in[7] << 24) + ((u32)in[5] << 8));
                word += 2;
                in += 8;
                offset += 8;
            } while (offset < size);
        }
        for (index = 0; index < wordCount; ++index) {
            words[index] ^= state->chain[index];
        }
        methods->write(context, words, words);
        for (index = 0; index < wordCount; ++index) {
            state->chain[index] = words[index];
        }
        offset = 0;
        if (size) {
            u32 *word = words;
            u8 *out = output;
            do {
                out[0] = (u8)word[0];
                out[1] = (u8)(word[0] >> 8);
                out[2] = (u8)(word[0] >> 16);
                out[3] = (u8)(word[0] >> 24);
                out[4] = (u8)word[1];
                out[5] = (u8)(word[1] >> 8);
                out[6] = (u8)(word[1] >> 16);
                out[7] = (u8)(word[1] >> 24);
                word += 2;
                out += 8;
                offset += 8;
            } while (offset < size);
        }
        length -= size;
        input += size;
        output += size;
        count += size;
    }
    *processed = count;
    return 0;
}
