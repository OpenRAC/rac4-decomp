/* cflags: @ee296 @eeas -O2 -G0 */
/* RAC3 reference: OpenRAC/rac3-decomp func_L39_004F58D0. */
#include "common.h"
#include "names/pal/levels.h"

typedef struct {
    u32 *words;
    u32 blockSize;
} PalRecordBuffer;

typedef void (*PalRecordTransform)(void *, u32 *, const u32 *);

typedef struct {
    u8 pad00[8];
    PalRecordTransform write;
    PalRecordTransform read;
} PalRecordMethods;

s32 ecb_encrypt_blocks_mp_menu(PalRecordBuffer *buffer, const PalRecordMethods *methods, void *transform, u8 *dest, u32 *length, const u8 *source, u32 remaining)
{
    u32 blockSize = buffer->blockSize;
    u32 *words = buffer->words;
    u32 transferred = 0;
    u32 i;
    u32 j;

    while (remaining >= blockSize) {
        for (i = 0, j = 0; i < blockSize; i += 8, j += 2) {
            words[j] = source[i] + ((u32)source[i + 1] << 8)
                       + ((u32)source[i + 2] << 16) + ((u32)source[i + 3] << 24);
            words[j + 1] = source[i + 4] + ((u32)source[i + 5] << 8)
                           + ((u32)source[i + 6] << 16) + ((u32)source[i + 7] << 24);
        }
        methods->write(transform, words, words);
        for (i = 0, j = 0; i < blockSize; i += 8, j += 2) {
            dest[i] = words[j];
            dest[i + 1] = words[j] >> 8;
            dest[i + 2] = words[j] >> 16;
            dest[i + 3] = words[j] >> 24;
            dest[i + 4] = words[j + 1];
            dest[i + 5] = words[j + 1] >> 8;
            dest[i + 6] = words[j + 1] >> 16;
            dest[i + 7] = words[j + 1] >> 24;
        }
        remaining -= blockSize;
        source += blockSize;
        dest += blockSize;
        transferred += blockSize;
    }
    *length = transferred;
    return 0;
}
