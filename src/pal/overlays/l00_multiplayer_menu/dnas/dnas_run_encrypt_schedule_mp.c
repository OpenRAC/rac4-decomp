/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"

// A word-scrambling pass list: `dnas_run_encrypt_schedule_mp` decodes a code into up to seven 4-bit steps and runs
// each step's pass from the table; the passes transform the words in [start, end) that
// dnas_offset_not_listed_mp_2 does not exclude (xor with a key, rotate left, swap bytes).

typedef s32 (*WordPass)(u32 *start, u32 *end, u32 *base, s32 count, s32 *excluded);

extern u32 dnas_normalize_code_mp_2(s32 value);
extern s32 dnas_offset_not_listed_mp_2(s32 offset, s32 count, s32 *offsets);
extern WordPass dnas_mp_encrypt_word_ops[];

static inline u32 shuffle_bytes(u32 value)
{
    s32 word = (s32)value;
    return ((s32)(value << 16) & 0x00FF0000) | ((word >> 8) & 0xFF)
         | ((s32)(value << 8) & 0xFF000000) | ((word >> 16) & 0xFF00);
}

static inline u32 rotate_left_thirteen(u32 value)
{
    return ((s32)(value << 13) & -0x2000) | (value >> 19);
}

static inline u32 rotate_left_eight(u32 value)
{
    return ((s32)(value << 8) & -0x100) | (value >> 24);
}

typedef enum {
    Xor,
    RotateLeftThirteen,
    RotateLeftEight,
    ShuffleBytes,
    RotateThirteenAndXor,
    RotateEightXorAndShuffle,
} WordTransform;

static inline s32 transform_words(u32 *start, u32 *end, u32 *base, s32 count,
                                  s32 *excluded, WordTransform transform, u32 mask)
{
    while ((s32)start < (s32)end) {
        const u32 key = mask;
        if (dnas_offset_not_listed_mp_2((u32)start - (u32)base, count, excluded) > 0) {
            switch (transform) {
            case Xor:
                *start ^= key;
                break;
            case RotateLeftThirteen:
                *start = rotate_left_thirteen(*start);
                break;
            case RotateLeftEight:
                *start = rotate_left_eight(*start);
                break;
            case ShuffleBytes:
                *start = shuffle_bytes(*start);
                break;
            case RotateThirteenAndXor:
                *start = rotate_left_thirteen(*start) ^ key;
                break;
            case RotateEightXorAndShuffle:
                *start = shuffle_bytes(rotate_left_eight(*start) ^ key);
                break;
            }
        }
        ++start;
    }
    return 0;
}

s32 dnas_run_encrypt_schedule_mp(u32 *start, u32 *end, u32 *base, s32 code, s32 count, s32 *excluded)
{
    s32 steps = dnas_normalize_code_mp_2(code);
    s32 n = (u32)steps >> 28;
    s32 i;

    for (i = 0; i < n; i++) {
        dnas_mp_encrypt_word_ops[(steps >> (i * 4)) & 0xF](start, end, base, count, excluded);
    }
    return 0;
}

s32 dnas_word_xor_first_key_mp_2(u32 *start, u32 *end, u32 *base, s32 count, s32 *excluded)
{
    return transform_words(start, end, base, count, excluded, Xor, 0x09F8ED17U);
}

s32 dnas_word_xor_second_key_mp_2(u32 *start, u32 *end, u32 *base, s32 count, s32 *excluded)
{
    return transform_words(start, end, base, count, excluded, Xor, 0xA95128C3U);
}

s32 dnas_word_rotl13_mp_2(u32 *start, u32 *end, u32 *base, s32 count, s32 *excluded)
{
    return transform_words(start, end, base, count, excluded, RotateLeftThirteen, 0);
}

/* Rotates every word from word to end left by 8 bits. Words whose offset from base is in the
   skip list are left alone. Returns 0. */
s32 dnas_word_rotl8_mp_2(u32 *start, u32 *end, u32 *base, s32 count, s32 *excluded)
{
    return transform_words(start, end, base, count, excluded, RotateLeftEight, 0);
}

/* Permutes the bytes of every word from word to end (byte 0 moves to 2, 1 to 0, 2 to 3, 3 to 1).
   Words whose offset from base is in the skip list are left alone. Returns 0. */
s32 dnas_word_shuffle_mp_2(u32 *start, u32 *end, u32 *base, s32 count, s32 *excluded)
{
    return transform_words(start, end, base, count, excluded, ShuffleBytes, 0);
}

s32 dnas_word_rotl13_xor_mp_2(u32 *start, u32 *end, u32 *base, s32 count, s32 *excluded)
{
    return transform_words(start, end, base, count, excluded, RotateThirteenAndXor, 0x09F8ED17U);
}

s32 dnas_word_rotl8_xor_shuffle_mp_2(u32 *start, u32 *end, u32 *base, s32 count, s32 *excluded)
{
    return transform_words(start, end, base, count, excluded, RotateEightXorAndShuffle, 0xA95128C3U);
}
