/* cflags: @ee296 -O2 -G0 -fno-strict-aliasing */
#include "common.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"

typedef s32 (*Transform)(u32 *, u32 *, u32 *, s32, const u32 *);
extern Transform dnas_exit_operations[8];
extern Transform dnas_mp_menu_block_entry_ops[8];
extern u32 alg_mask_nibbles(s32);

static inline s32 apply_transforms(s32 inverse, u32 *start, u32 *end, u32 *base, s32 operations, s32 limit, const u32 *entries) {
    s32 i = 0;
    s32 code = alg_mask_nibbles(operations);
    s32 count = (u32)code >> 28;

    for (; i < count; i++) {
        s32 slot = (code >> (i * 4)) & 15;
        if (inverse) {
            dnas_exit_operations[slot](start, end, base, limit, entries);
        } else {
            dnas_mp_menu_block_entry_ops[slot](start, end, base, limit, entries);
        }
    }
    return 0;
}

/* Runs the exit (re-encrypting) steps chosen by `mode` over the block, in order, and returns 0. */
s32 dnas_block_exit_mp_menu(u32 *start, u32 *end, u32 *base, s32 operations, s32 limit, const u32 *entries) {
    return apply_transforms(1, start, end, base, operations, limit, entries);
}

s32 dnas_block_entry_mp_menu(u32 *start, u32 *end, u32 *base, s32 operations, s32 limit, const u32 *entries) {
    return apply_transforms(0, start, end, base, operations, limit, entries);
}

extern s32 alg_id_not_in_list(s32 offset, s32 count, s32 *offsets);

static inline u32 rotateLeft8(u32 value)
{
    return ((value << 8) & 0xFFFFFF00) | (value >> 24);
}

static inline u32 rotateRight8(u32 value)
{
    return (((s32)value >> 8) & 0x00FFFFFF) | ((value << 24) & 0xFF000000);
}

static inline u32 rotateLeft13(u32 value)
{
    return ((value << 13) & 0xFFFFE000) | (value >> 19);
}

static inline u32 rotateRight13(u32 value)
{
    return (((s32)value >> 13) & 0x0007FFFF) | ((value << 19) & 0xFFF80000);
}

static inline u32 shuffleWord(u32 value)
{
    u32 middle = (value << 16) & 0x00FF0000;
    middle |= ((s32)value >> 8) & 0xFF;
    middle |= (value << 8) & 0xFF000000;
    middle |= ((s32)value >> 16) & 0xFF00;
    return middle;
}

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

s32 dnas_exit_mask_a_mp_menu(u32 *cursor, u32 *end, u32 *base, s32 count, const u32 *offsets)
{
    return transformWords(cursor, end, base, count, offsets, XorFirst);
}

/* XORs each word from p up to end with 0xA95128C3, except the offsets on the skip list. Returns
   0. */
s32 dnas_exit_mask_b_mp_menu(u32 *cursor, u32 *end, u32 *block_base, s32 count, const u32 *offsets)
{
    return transformWords(cursor, end, block_base, count, offsets, XorSecond);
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

/* Permutes the bytes of each word, rotates left by 13 and by 8 bits and XORs with 0x09F8ED17
   from the start to `end`, leaving out the offsets on the skip list. Returns 0. */
s32 dnas_exit_word_mix(u32 *cursor, u32 *end, u32 *block_base, s32 skip_count, const u32 *offsets)
{
    return transformWords(cursor, end, block_base, skip_count, offsets, ShuffleAndRotate);
}

s32 dnas_entry_rotate_byte(u32 *cursor, u32 *end, u32 *base, s32 count, const u32 *offsets)
{
    return transformWords(cursor, end, base, count, offsets, RotateRightByte);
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
