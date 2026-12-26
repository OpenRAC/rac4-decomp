/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/pal/levels.h"

extern s32 dnas_offset_not_listed_mp_2(s32 offset, s32 count, s32 *offsets);

static inline u32 shuffle_then_rotate(u32 value)
{
    s32 word = (s32)value;
    s32 shuffled = ((s32)(value << 16) & 0x00FF0000) | ((word >> 8) & 0xFF)
                 | ((s32)(value << 8) & 0xFF000000) | ((word >> 16) & 0xFF00);
    s32 rotated = ((s32)((u32)shuffled << 13) & -0x2000) | ((u32)shuffled >> 19);
    return (((s32)((u32)rotated << 8) & -0x100) | ((u32)rotated >> 24)) ^ 0x09F8ED17;
}

static inline u32 rotate_right_thirteen(u32 value)
{
    return (((s32)value >> 13) & 0x7FFFF) | ((value << 19) & 0xFFF80000);
}

typedef enum {
    ShuffleRotateAndXor,
    Xor,
    RotateRightThirteen,
} WordTransform;

static inline s32 transform_words(u32 *start, u32 *end, u32 *base, s32 count,
                                  s32 *excluded, WordTransform transform, u32 mask)
{
    while ((s32)start < (s32)end) {
        const u32 key = mask;
        if (dnas_offset_not_listed_mp_2((u32)start - (u32)base, count, excluded) > 0) {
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

s32 dnas_word_shuffle_rotl_xor_mp_2(u32 *start, u32 *end, u32 *base, s32 count, s32 *excluded)
{
    return transform_words(start, end, base, count, excluded, ShuffleRotateAndXor, 0);
}

s32 dnas_word_decrypt_xor_first_key_mp_2(u32 *start, u32 *end, u32 *base, s32 count, s32 *excluded)
{
    return transform_words(start, end, base, count, excluded, Xor, 0x09F8ED17U);
}

s32 dnas_word_decrypt_xor_second_key_mp_2(u32 *start, u32 *end, u32 *base, s32 count, s32 *excluded)
{
    return transform_words(start, end, base, count, excluded, Xor, 0xA95128C3U);
}

s32 dnas_word_rotr13_mp_2(u32 *start, u32 *end, u32 *base, s32 count, s32 *excluded)
{
    return transform_words(start, end, base, count, excluded, RotateRightThirteen, 0);
}
