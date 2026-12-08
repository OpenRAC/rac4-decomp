/* cflags: @ee296 -O2 -G0 -fno-strict-aliasing */
/* PAL SCES_532.85 near draft.
 * BYTES 10/420 (8 words differ).
 * The eight differing instructions are in the first two packed input words. The +0xC callback
 * slot takes the scratch words as both input and output. Confirm the callback signature and
 * positive 8-byte-granular block sizes. The prior draft compiled to 428 bytes for a 420-byte
 * retail body.
 * Relocation bindings and private interfaces still require independent verification.
 * Reproduce: python3 tools/check_func.py --version pal func_L00_00531D78 nonmatching/pal/l00_multiplayer_menu/func_L00_00531D78.c --diff
 */
#include "common.h"

typedef struct {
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
    u32 high = (u32)src[3] << 24;
    u32 midHigh = (u32)src[2] << 16;
    u32 midLow = (u32)src[1] << 8;
    u32 low = src[0];

    return (low + high) + (midHigh + midLow);
}

s32 func_L00_00531D78(PalRecordBlockBuffer *state, const PalRecordBlockMethods *methods,
                                  void *context, u8 *output, u32 *processed, const u8 *input,
                                  u32 length)
{
    u32 count = 0;
    u32 size = state->blockSize;
    u32 *words = state->scratch;

    while (length >= size) {
        u32 offset;


        offset = 0;
        if (size != 0) {
            u32 *word = words;
            const u8 *in = input;
            do {
                offset += 8;
                word[0] = readWord(in);
            word[1] = (u32)in[4] + ((u32)in[7] << 24)
                    + (((u32)in[6] << 16) + ((u32)in[5] << 8));
            word += 2;
            in += 8;
            } while (offset < size);
        }
        methods->read(context, words, words);
        offset = 0;
        if (size != 0) {
            const u32 *word = words;
            u8 *out = output;
            do {
                offset += 8;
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
