/* cflags: @ee296 @eeas -O2 -G0 */
/* OpenRAC/rac3-decomp references: func_L39_004F7A20, func_L39_004F7E70, func_L39_004F7F30, func_L39_004F8030, func_L39_004F7AF8, func_L39_004F7B98. */
#include "common.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"

typedef s32 (*PalMenuWordTransform)(s32, s32, s32, s32, s32 *);

extern PalMenuWordTransform dnas_mp_exit_word_ops[];
extern u32 dnas_normalize_code_mp(s32);
extern s32 dnas_offset_not_listed_mp(s32, s32, s32 *);

s32 dnas_apply_exit_operations_mp(s32 cursor, s32 end, s32 base, s32 selection, s32 skipCount, s32 *skipOffsets)
{
    u32 operations = dnas_normalize_code_mp(selection);
    s32 count = operations >> 28;
    s32 i;

    for (i = 0; i < count; i++) {
        dnas_mp_exit_word_ops[((s32)operations >> (i * 4)) & 0xF](cursor, end, base, skipCount, skipOffsets);
    }
    return 0;
}

s32 dnas_word_rotl13_xor_mp(s32 cursor, s32 end, s32 base, s32 skipCount, s32 *skipOffsets)
{
    for (; cursor < end; cursor += sizeof(u32)) {
        if (dnas_offset_not_listed_mp(cursor - base, skipCount, skipOffsets) > 0) {
            u32 word = *(u32 *)cursor;
            *(u32 *)cursor = (((word << 13) & 0xFFFFE000) | (word >> 19)) ^ 0x09F8ED17;
        }
    }
    return 0;
}

s32 dnas_word_rotl8_xor_shuffle_mp(s32 cursor, s32 end, s32 base, s32 skipCount, s32 *skipOffsets)
{
    for (; cursor < end; cursor += sizeof(u32)) {
        if (dnas_offset_not_listed_mp(cursor - base, skipCount, skipOffsets) > 0) {
            u32 word = *(u32 *)cursor;
            s32 adjusted = ((word << 8) & 0xFFFFFF00) | (word >> 24);
            adjusted ^= 0xA95128C3;
            *(s32 *)cursor = ((s32)((u32)adjusted << 16) & 0x00FF0000) | ((adjusted >> 8) & 0xFF) |
                             ((s32)((u32)adjusted << 8) & 0xFF000000) | ((adjusted >> 16) & 0xFF00);
        }
    }
    return 0;
}

s32 dnas_word_shuffle_rotl_xor_mp(s32 cursor, s32 end, s32 base, s32 skipCount, s32 *skipOffsets)
{
    for (; cursor < end; cursor += sizeof(u32)) {
        if (dnas_offset_not_listed_mp(cursor - base, skipCount, skipOffsets) > 0) {
            s32 word = *(s32 *)cursor;
            u32 reordered = ((s32)((u32)word << 16) & 0x00FF0000) | ((word >> 8) & 0xFF) |
                            ((s32)((u32)word << 8) & 0xFF000000) | ((word >> 16) & 0xFF00);
            u32 rotated = ((reordered << 13) & 0xFFFFE000) | (reordered >> 19);
            u32 shifted = ((rotated << 8) & 0xFFFFFF00) | (rotated >> 24);
            *(s32 *)cursor = shifted ^ 0x09F8ED17;
        }
    }
    return 0;
}

/* XORs every word from word to end with 0x09F8ED17. Words whose offset from base is in the skip
   list are left alone. Returns 0. */
s32 dnas_word_xor_09f8ed17_mp(s32 cursor, s32 end, s32 base, s32 skipCount, s32 *skipOffsets)
{
    while (cursor < end) {
        if (dnas_offset_not_listed_mp(cursor - base, skipCount, skipOffsets) > 0) {
            *(u32 *)cursor ^= 0x09F8ED17;
        }
        cursor += sizeof(u32);
    }
    return 0;
}

s32 dnas_word_xor_second_key_mp(s32 cursor, s32 end, s32 base, s32 skipCount, s32 *skipOffsets)
{
    while (cursor < end) {
        if (dnas_offset_not_listed_mp(cursor - base, skipCount, skipOffsets) > 0) {
            *(u32 *)cursor ^= 0xA95128C3;
        }
        cursor += sizeof(u32);
    }
    return 0;
}
