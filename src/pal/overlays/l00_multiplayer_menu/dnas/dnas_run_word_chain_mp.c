/* cflags: @ee296 @eeas -O2 -G0 */
/* OpenRAC/rac3-decomp references: func_L39_004F8148, func_L39_004F8690, func_L39_004F87A0, func_L39_004F8220, func_L39_004F82C0, func_L39_004F8360, func_L39_004F8420, func_L39_004F84E0. */
#include "common.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"

typedef s32 (*PalMenuWordTransform)(s32, s32, s32, s32, s32 *);

extern PalMenuWordTransform dnas_word_passes[];
extern u32 dnas_normalize_code_mp(s32);
extern s32 dnas_offset_not_listed_mp(s32, s32, s32 *);

/* Turns code into up to seven 4-bit steps and runs the word pass selected by each step over the
   range. Returns 0. */
s32 dnas_run_word_chain_mp(s32 cursor, s32 end, s32 base, s32 selection, s32 skipCount, s32 *skipOffsets)
{
    u32 operations = dnas_normalize_code_mp(selection);
    s32 count = operations >> 28;
    s32 i;

    for (i = 0; i < count; i++) {
        dnas_word_passes[((s32)operations >> (i * 4)) & 0xF](cursor, end, base, skipCount, skipOffsets);
    }
    return 0;
}

/* Permutes the bytes of every word from word to end, XORs it with 0xA95128C3 and rotates it
   right by 8 bits. Words whose offset from base is in the skip list are left alone. Returns 0. */
s32 dnas_word_unshuffle_xor_rotr8_mp(s32 cursor, s32 end, s32 base, s32 skipCount, s32 *skipOffsets)
{
    for (; cursor < end; cursor += sizeof(u32)) {
        if (dnas_offset_not_listed_mp(cursor - base, skipCount, skipOffsets) > 0) {
            s32 word = *(s32 *)cursor;
            s32 adjusted = (((s32)((u32)word << 8) & 0xFF00) | ((word >> 8) & 0xFF0000)) |
                           (((word >> 16) & 0xFF) | ((s32)((u32)word << 16) & 0xFF000000));
            adjusted ^= 0xA95128C3;
            *(s32 *)cursor = ((adjusted >> 8) & 0xFFFFFF) |
                             ((s32)((u32)adjusted << 24) & 0xFF000000);
        }
    }
    return 0;
}

/* XORs every word from word to end with 0x09F8ED17, rotates it right by 8 and then 13 bits and
   permutes its bytes. Words whose offset from base is in the skip list are left alone. Returns
   0. */
s32 dnas_word_xor_rotr_unshuffle_mp(s32 cursor, s32 end, s32 base, s32 skipCount, s32 *skipOffsets)
{
    for (; cursor < end; cursor += sizeof(u32)) {
        if (dnas_offset_not_listed_mp(cursor - base, skipCount, skipOffsets) > 0) {
            s32 word = *(s32 *)cursor ^ 0x09F8ED17;
            s32 firstRotation = ((word >> 8) & 0xFFFFFF) | ((s32)((u32)word << 24) & 0xFF000000);
            s32 secondRotation = ((firstRotation >> 13) & 0x7FFFF) |
                                 ((s32)((u32)firstRotation << 19) & 0xFFF80000);
            *(s32 *)cursor = (((s32)((u32)secondRotation << 8) & 0xFF00) |
                              ((secondRotation >> 8) & 0xFF0000)) |
                             (((secondRotation >> 16) & 0xFF) |
                              ((s32)((u32)secondRotation << 16) & 0xFF000000));
        }
    }
    return 0;
}

s32 dnas_word_pass_xor_first_key_mp(s32 cursor, s32 end, s32 base, s32 skipCount, s32 *skipOffsets)
{
    while (cursor < end) {
        if (dnas_offset_not_listed_mp(cursor - base, skipCount, skipOffsets) > 0) {
            *(u32 *)cursor ^= 0x09F8ED17;
        }
        cursor += sizeof(u32);
    }
    return 0;
}

s32 dnas_word_pass_xor_second_key_mp(s32 cursor, s32 end, s32 base, s32 skipCount, s32 *skipOffsets)
{
    while (cursor < end) {
        if (dnas_offset_not_listed_mp(cursor - base, skipCount, skipOffsets) > 0) {
            *(u32 *)cursor ^= 0xA95128C3;
        }
        cursor += sizeof(u32);
    }
    return 0;
}

s32 dnas_word_rotr13_mp(s32 cursor, s32 end, s32 base, s32 skipCount, s32 *skipOffsets)
{
    for (; cursor < end; cursor += sizeof(u32)) {
        if (dnas_offset_not_listed_mp(cursor - base, skipCount, skipOffsets) > 0) {
            s32 word = *(s32 *)cursor;
            *(s32 *)cursor = ((word >> 13) & 0x7FFFF) | ((s32)((u32)word << 19) & 0xFFF80000);
        }
    }
    return 0;
}

s32 dnas_word_rotr8_mp(s32 cursor, s32 end, s32 base, s32 skipCount, s32 *skipOffsets)
{
    for (; cursor < end; cursor += sizeof(u32)) {
        if (dnas_offset_not_listed_mp(cursor - base, skipCount, skipOffsets) > 0) {
            s32 word = *(s32 *)cursor;
            *(s32 *)cursor = ((word >> 8) & 0xFFFFFF) | ((s32)((u32)word << 24) & 0xFF000000);
        }
    }
    return 0;
}

/* Permutes the bytes of every word from p to end (byte 0 moves to 1, 1 to 3, 2 to 0, 3 to 2),
   skipping offsets in the list. Returns 0. */
s32 dnas_word_unshuffle_mp(s32 cursor, s32 end, s32 base, s32 skipCount, s32 *skipOffsets)
{
    for (; cursor < end; cursor += sizeof(u32)) {
        if (dnas_offset_not_listed_mp(cursor - base, skipCount, skipOffsets) > 0) {
            s32 word = *(s32 *)cursor;
            *(s32 *)cursor = (((s32)((u32)word << 8) & 0xFF00) | ((word >> 8) & 0xFF0000)) |
                             (((word >> 16) & 0xFF) | ((s32)((u32)word << 16) & 0xFF000000));
        }
    }
    return 0;
}
