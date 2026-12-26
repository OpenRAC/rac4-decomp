/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/pal/levels.h"

// Five word passes over the words in [start, end) that dnas_offset_not_listed_mp_2 does not exclude. They use
// right rotations and the reverse of the byte shuffle in L00_005645B8.c, some with an xor key.

extern s32 dnas_offset_not_listed_mp_2(s32 offset, s32 count, s32 *offsets);

static inline u32 rotate_right_eight(u32 value)
{
    return (((s32)value >> 8) & 0xFFFFFF) | ((value << 24) & 0xFF000000);
}

static inline u32 rotate_right_thirteen(u32 value)
{
    return (((s32)value >> 13) & 0x7FFFF) | ((value << 19) & 0xFFF80000);
}

static inline u32 unshuffle_bytes(u32 value)
{
    s32 word = (s32)value;
    return (((value << 8) & 0xFF00) | ((word >> 16) & 0xFF)) | (((word >> 8) & 0xFF0000) | ((value << 16) & 0xFF000000));
}

s32 dnas_word_rotr8_mp_2(u32 *start, u32 *end, u32 *base, s32 count, s32 *excluded)
{
    while ((s32)start < (s32)end) {
        if (dnas_offset_not_listed_mp_2((u32)start - (u32)base, count, excluded) > 0) {
            *start = rotate_right_eight(*start);
        }
        ++start;
    }
    return 0;
}

s32 dnas_word_unshuffle_mp_2(u32 *start, u32 *end, u32 *base, s32 count, s32 *excluded)
{
    while ((s32)start < (s32)end) {
        if (dnas_offset_not_listed_mp_2((u32)start - (u32)base, count, excluded) > 0) {
            *start = unshuffle_bytes(*start);
        }
        ++start;
    }
    return 0;
}

/* XORs every word from word to end with 0x09F8ED17 and rotates it right by 13 bits. Words whose
   offset from base is in the skip list are left alone. Returns 0. */
s32 dnas_word_xor_rotr13_mp_2(u32 *start, u32 *end, u32 *base, s32 count, s32 *excluded)
{
    while ((s32)start < (s32)end) {
        if (dnas_offset_not_listed_mp_2((u32)start - (u32)base, count, excluded) > 0) {
            *start = rotate_right_thirteen(*start ^ 0x09F8ED17);
        }
        ++start;
    }
    return 0;
}

/* Permutes the bytes of every word from word to end, XORs it with 0xA95128C3 and rotates it
   right by 8 bits. Words whose offset from base is in the skip list are left alone. Returns 0. */
s32 dnas_word_unshuffle_xor_rotr8_mp_2(u32 *start, u32 *end, u32 *base, s32 count, s32 *excluded)
{
    while ((s32)start < (s32)end) {
        if (dnas_offset_not_listed_mp_2((u32)start - (u32)base, count, excluded) > 0) {
            *start = rotate_right_eight(unshuffle_bytes(*start) ^ 0xA95128C3);
        }
        ++start;
    }
    return 0;
}

/* XORs every word from word to end with 0x09F8ED17, rotates it right by 8 and then 13 bits and
   permutes its bytes. Words whose offset from base is in the skip list are left alone. Returns
   0. */
s32 dnas_word_xor_rotr_unshuffle_mp_2(u32 *start, u32 *end, u32 *base, s32 count, s32 *excluded)
{
    while ((s32)start < (s32)end) {
        if (dnas_offset_not_listed_mp_2((u32)start - (u32)base, count, excluded) > 0) {
            *start = unshuffle_bytes(rotate_right_thirteen(rotate_right_eight(*start ^ 0x09F8ED17)));
        }
        ++start;
    }
    return 0;
}
