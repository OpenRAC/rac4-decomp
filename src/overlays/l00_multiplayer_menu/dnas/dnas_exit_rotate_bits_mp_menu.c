/* cflags: @ee296 -O2 -G0 -fno-strict-aliasing */
#include "common.h"
#include "names/levels.h"

typedef s32 (*Transform)(u32 *, u32 *, u32 *, s32, const u32 *);


extern s32 alg_id_not_in_list(s32 offset, s32 count, s32 *offsets);

/* Returns the word rotated left by 8 bits. */
static inline u32 rotateLeft8(u32 value)
{
    return ((value << 8) & 0xFFFFFF00) | (value >> 24);
}

/* Returns the word rotated right by 8 bits. */
static inline u32 rotateRight8(u32 value)
{
    return (((s32)value >> 8) & 0x00FFFFFF) | ((value << 24) & 0xFF000000);
}

/* Returns the word rotated left by 13 bits. */
static inline u32 rotateLeft13(u32 value)
{
    return ((value << 13) & 0xFFFFE000) | (value >> 19);
}

/* Returns the word rotated right by 13 bits. */
static inline u32 rotateRight13(u32 value)
{
    return (((s32)value >> 13) & 0x0007FFFF) | ((value << 19) & 0xFFF80000);
}

/* Returns the word with its bytes permuted. */
static inline u32 shuffleWord(u32 value)
{
    u32 middle = (value << 16) & 0x00FF0000;
    middle |= ((s32)value >> 8) & 0xFF;
    middle |= (value << 8) & 0xFF000000;
    middle |= ((s32)value >> 16) & 0xFF00;
    return middle;
}

/* Returns the word with the byte permutation of `shuffleWord` undone. */
static inline u32 restoreWord(u32 value)
{
    u32 middle = (value << 8) & 0xFF00;
    u32 outer;

    middle |= ((s32)value >> 8) & 0x00FF0000;
    outer = ((s32)value >> 16) & 0xFF;
    outer |= (value << 16) & 0xFF000000;
    return middle | outer;
}

typedef enum {
    XorFirst,
    XorSecond,
    RotateLeftThirteen,
    ShuffleAndRotate,
    RotateLeftByte,
    ShuffleBytes,
    RotateLeft13AndXor,
    RotateXorAndShuffle,
    RotateRightByte,
    RestoreBytes,
    XorAndRotateRight13,
    RestoreXorAndRotate,
    XorRotateAndRestore,
} WordTransform;

/* Applies the chosen transform to every word up to `end` that is not on the skip list. */
static inline s32 transformWords(u32 *cursor, u32 *end, u32 *base,
                                 s32 count, const u32 *offsets, WordTransform transform)
{
    for (; (s32)cursor < (s32)end; ++cursor) {
        if (alg_id_not_in_list((s32)cursor - (s32)base, count, (s32 *)offsets) > 0) {
            u32 value = *cursor;

            switch (transform) {
            case RestoreXorAndRotate:
                *cursor = rotateRight8(restoreWord(value) ^ 0xA95128C3);
                break;
            case XorRotateAndRestore:
                *cursor = restoreWord(rotateRight13(rotateRight8(value ^ 0x09F8ED17)));
                break;
            case XorFirst:
                *cursor = value ^ 0x09F8ED17;
                break;
            case XorSecond:
                *cursor = value ^ 0xA95128C3;
                break;
            case RotateLeftThirteen:
                *cursor = rotateLeft13(value);
                break;
            case ShuffleAndRotate:
                *cursor = rotateLeft8(rotateLeft13(shuffleWord(value))) ^ 0x09F8ED17;
                break;
            case RotateLeftByte:
                *cursor = rotateLeft8(value);
                break;
            case ShuffleBytes:
                *cursor = shuffleWord(value);
                break;
            case RotateLeft13AndXor:
                *cursor = (rotateLeft13(value) ^ 0x09F8ED17);
                break;
            case RotateXorAndShuffle:
                *cursor = shuffleWord(rotateLeft8(value) ^ 0xA95128C3);
                break;
            case RotateRightByte:
                *cursor = rotateRight8(value);
                break;
            case RestoreBytes:
                *cursor = restoreWord(value);
                break;
            case XorAndRotateRight13:
                *cursor = rotateRight13(value ^ 0x09F8ED17);
                break;
            }
        }
    }
    return 0;
}

/* Rotates each word left by 13 bits from the start to `end`, leaving out the offsets on the skip
   list. Returns 0. */
s32 dnas_exit_rotate_bits_mp_menu(u32 *word, u32 *end, u32 *block_base, s32 skip_count, const u32 *skip_list)
{
    return transformWords(word, end, block_base, skip_count, skip_list, RotateLeftThirteen);
}

/* Rotates each word left by 8 bits from the start to `end`, leaving out the offsets on the skip
   list. Returns 0. */
s32 dnas_exit_rotate_byte_mp_menu(u32 *word, u32 *end, u32 *block_base, s32 skip_count, const u32 *skip_list)
{
    return transformWords(word, end, block_base, skip_count, skip_list, RotateLeftByte);
}

/* Permutes the bytes of each word from the start to `end`, leaving out the offsets on the skip
   list. Returns 0. */
s32 dnas_exit_shuffle_mp_menu(u32 *word, u32 *end, u32 *block_base, s32 skip_count, const u32 *skip_list)
{
    return transformWords(word, end, block_base, skip_count, skip_list, ShuffleBytes);
}

/* Rotates each word left by 13 bits and XORs it with 0x09F8ED17 from the start to `end`, leaving
   out the offsets on the skip list. Returns 0. */
s32 dnas_exit_rotate_mask_mp_menu(u32 *word, u32 *end, u32 *block_base, s32 skip_count, const u32 *skip_list)
{
    return transformWords(word, end, block_base, skip_count, skip_list, RotateLeft13AndXor);
}

/* Rotates each word left by 8 bits, XORs it with 0xA95128C3 and permutes its bytes from the
   start to `end`, leaving out the offsets on the skip list. Returns 0. */
s32 dnas_exit_byte_mix(u32 *word, u32 *end, u32 *block_base, s32 skip_count, const u32 *skip_list)
{
    return transformWords(word, end, block_base, skip_count, skip_list, RotateXorAndShuffle);
}

/* Undoes the byte permutation of each word from the start to `end`, leaving out the offsets on
   the skip list. Returns 0. */
s32 dnas_entry_shuffle(u32 *word, u32 *end, u32 *block_base, s32 skip_count, const u32 *skip_list)
{
    return transformWords(word, end, block_base, skip_count, skip_list, RestoreBytes);
}

/* XORs each word with 0x09F8ED17 and rotates it right by 13 bits from the start to `end`,
   leaving out the offsets on the skip list. Returns 0. */
s32 dnas_entry_unmask_rotate(u32 *word, u32 *end, u32 *block_base, s32 skip_count, const u32 *skip_list)
{
    return transformWords(word, end, block_base, skip_count, skip_list, XorAndRotateRight13);
}

/* Undoes the byte permutation, XORs with 0xA95128C3 and rotates each word right by 8 bits from
   the start to `end`, leaving out the offsets on the skip list. Returns 0. */
s32 dnas_entry_byte_mix(u32 *word, u32 *end, u32 *block_base, s32 skip_count, const u32 *skip_list)
{
    return transformWords(word, end, block_base, skip_count, skip_list, RestoreXorAndRotate);
}

/* XORs with 0x09F8ED17, rotates right by 8 then 13 bits and undoes the byte permutation of each
   word from the start to `end`, leaving out the offsets on the skip list. Returns 0. */
s32 dnas_entry_word_mix(u32 *word, u32 *end, u32 *block_base, s32 skip_count, const u32 *skip_list)
{
    return transformWords(word, end, block_base, skip_count, skip_list, XorRotateAndRestore);
}
