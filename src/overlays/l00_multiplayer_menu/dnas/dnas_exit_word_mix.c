/* cflags: @ee296 -O2 -G0 */
/* C from the PAL source L00_00564BC8 (same code), renamed to the US addresses retail uses. */
#include "common.h"
#include "names/levels.h"

extern s32 alg_id_not_in_list(s32 offset, s32 count, s32 *offsets);

/* Permutes the bytes of the word, rotates it left by 13 and by 8 bits and XORs it with
   0x09F8ED17. */
static inline u32 shuffle_then_rotate(u32 value)
{
    s32 word = (s32)value;
    s32 shuffled = ((s32)(value << 16) & 0x00FF0000) | ((word >> 8) & 0xFF)
                 | ((s32)(value << 8) & 0xFF000000) | ((word >> 16) & 0xFF00);
    s32 rotated = ((s32)((u32)shuffled << 13) & -0x2000) | ((u32)shuffled >> 19);
    return (((s32)((u32)rotated << 8) & -0x100) | ((u32)rotated >> 24)) ^ 0x09F8ED17;
}

/* Returns the word rotated right by 13 bits. */
static inline u32 rotate_right_thirteen(u32 value)
{
    return (((s32)value >> 13) & 0x7FFFF) | ((value << 19) & 0xFFF80000);
}

typedef enum {
    ShuffleRotateAndXor,
    Xor,
    RotateRightThirteen,
} WordTransform;

/* Applies the chosen transform to every word up to `end` that is not on the skip list. */
static inline s32 transform_words(u32 *start, u32 *end, u32 *base, s32 count,
                                  s32 *excluded, WordTransform transform, u32 mask)
{
    while ((s32)start < (s32)end) {
        const u32 key = mask;
        if (alg_id_not_in_list((u32)start - (u32)base, count, excluded) > 0) {
            switch (transform) {
            case ShuffleRotateAndXor:
                *start = shuffle_then_rotate(*start);
                break;
            case Xor:
                *start ^= key;
                break;
            case RotateRightThirteen:
                *start = rotate_right_thirteen(*start);
                break;
            }
        }
        ++start;
    }
    return 0;
}

/* Permutes the bytes of each word, rotates left by 13 and by 8 bits and XORs with 0x09F8ED17
   from the start to `end`, leaving out the offsets on the skip list. Returns 0. */
s32 dnas_exit_word_mix(u32 *word, u32 *end, u32 *block_base, s32 skip_count, s32 *skip_list)
{
    return transform_words(word, end, block_base, skip_count, skip_list, ShuffleRotateAndXor, 0);
}
