/* cflags: @ee296 -O2 -G0 -fno-strict-aliasing */
/* SIZE 552/544 with the official EE GCC 2.96 profile. Invokes slot +0xC, XORs its output with the preceding input and saves the current input.
 * The byte-packing loops and register assignment still differ.
 * Reproduce with tools/check_func.py --version pal func_L00_00531620 on this file. */
/* Reproduce with python3 tools/check_func.py --version pal func_L00_00531620
 * nonmatching/pal/l00_multiplayer_menu/func_L00_00531620.c --diff. */
#include "common.h"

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
    return (u32)src[0] + ((u32)src[3] << 24)
         + (((u32)src[2] << 16) + ((u32)src[1] << 8));
}

static inline void writeWord(u8 *dst, const u32 *src)
{
    dst[0] = (u8)*src;
    dst[1] = (u8)(*src >> 8);
    dst[2] = (u8)(*src >> 16);
    dst[3] = (u8)(*src >> 24);
}

s32 func_L00_00531620(PalRecordBlockBuffer *state, const PalRecordBlockMethods *methods,
                                  void *context, u8 *output, u32 *processed, const u8 *input,
                                  u32 length)
{
    u32 count = 0;
    u32 size = state->blockSize;
    u32 wordCount = size >> 2;
    u32 *words = state->scratch;

    while (length >= size) {
        u32 offset;
        u32 *word = words;
        const u8 *in = input;
        u8 *out;

        for (offset = 0; offset < size; offset += 8) {
            word[0] = readWord(in);
            word[1] = (u32)in[4] + ((u32)in[7] << 24)
                    + (((u32)in[6] << 16) + ((u32)in[5] << 8));
            word += 2;
            in += 8;
        }
        methods->read(context, words, words);
        for (offset = 0; offset < wordCount; ++offset) {
            words[offset] ^= state->chain[offset];
        }
        for (offset = 0; offset < wordCount; ++offset) {
            state->chain[offset] = ((const u32 *)input)[offset];
        }
        word = words;
        out = output;
        for (offset = 0; offset < size; offset += 8) {
            writeWord(out, word);
            writeWord(out + 4, word + 1);
            word += 2;
            out += 8;
        }
        length -= size;
        input += size;
        output += size;
        count += size;
    }
    *processed = count;
    return 0;
}
