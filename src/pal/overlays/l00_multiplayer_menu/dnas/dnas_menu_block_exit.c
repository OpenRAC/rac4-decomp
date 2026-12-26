/* cflags: @ee296 @eeas -O2 -G0 */
/* OpenRAC/rac3-decomp references: func_L39_004BDC08, func_L39_004BD5B8, func_L39_004BD658, func_L39_004BD6F8, func_L39_004BD7A8, func_L39_004BD858, func_L39_004BD930, func_L39_004BD9F0, func_L39_004BDAF0. */
#include "common.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"

typedef s32 (*PalMenuWordTransform)(s32, s32, s32, s32, s32 *);

extern PalMenuWordTransform dnas_menu_block_exit_ops[];
extern u32 crypto_normalize_id(s32);
extern s32 crypto_id_not_listed(s32, s32, s32 *);

/* Runs each word operation packed in the block mode over the range from `source` to
   `destination`. Returns 0. */
s32 dnas_menu_block_exit(s32 cursor, s32 end, s32 base, s32 selection, s32 skipCount, s32 *skipOffsets)
{
    u32 operations = crypto_normalize_id(selection);
    s32 count = operations >> 28;
    s32 i;

    for (i = 0; i < count; i++) {
        dnas_menu_block_exit_ops[((s32)operations >> (i * 4)) & 0xF](cursor, end, base, skipCount, skipOffsets);
    }
    return 0;
}

/* XORs every word before `end`, except the listed offsets from `base`, with 0x09F8ED17. Returns
   0. */
s32 dnas_menu_exit_mask_a(s32 address, s32 end, s32 base, s32 skip_count, s32 *skip_offsets)
{
    while (address < end) {
        if (crypto_id_not_listed(address - base, skip_count, skip_offsets) > 0) {
            *(u32 *)address ^= 0x09F8ED17;
        }
        address += sizeof(u32);
    }
    return 0;
}

/* XORs every word before `end`, except the listed offsets from `base`, with 0xA95128C3. Returns
   0. */
s32 dnas_menu_exit_mask_b(s32 cursor, s32 end, s32 base, s32 skipCount, s32 *skipOffsets)
{
    while (cursor < end) {
        if (crypto_id_not_listed(cursor - base, skipCount, skipOffsets) > 0) {
            *(u32 *)cursor ^= 0xA95128C3;
        }
        cursor += sizeof(u32);
    }
    return 0;
}

/* Rotates every word before `end` left by 13 bits, except the listed offsets from `base`.
   Returns 0. */
s32 dnas_menu_exit_rotate_bits(s32 cursor, s32 end, s32 base, s32 skipCount, s32 *skipOffsets)
{
    while (cursor < end) {
        if (crypto_id_not_listed(cursor - base, skipCount, skipOffsets) > 0) {
            u32 word = *(u32 *)cursor;
            *(u32 *)cursor = ((word << 13) & 0xFFFFE000) | ((word >> 19) & 0x1FFF);
        }
        cursor += sizeof(u32);
    }
    return 0;
}

s32 dnas_menu_exit_rotate_byte(s32 cursor, s32 end, s32 base, s32 skipCount, s32 *skipOffsets)
{
    while (cursor < end) {
        if (crypto_id_not_listed(cursor - base, skipCount, skipOffsets) > 0) {
            u32 word = *(u32 *)cursor;
            *(u32 *)cursor = ((word << 8) & 0xFFFFFF00) | ((word >> 24) & 0xFF);
        }
        cursor += sizeof(u32);
    }
    return 0;
}

/* Reorders the bytes of every word before `end`, except the listed offsets from `base`. Returns
   0. */
s32 dnas_menu_exit_shuffle(s32 address, s32 end, s32 base, s32 skip_count, s32 *skip_offsets)
{
    for (; address < end; address += sizeof(u32)) {
        if (crypto_id_not_listed(address - base, skip_count, skip_offsets) > 0) {
            s32 word = *(s32 *)address;
            *(s32 *)address = ((s32)((u32)word << 16) & 0x00FF0000) | ((word >> 8) & 0xFF) |
                             ((s32)((u32)word << 8) & 0xFF000000) | ((word >> 16) & 0xFF00);
        }
    }
    return 0;
}

/* Rotates every word before `end` left by 13 and XORs it with 0x09F8ED17, except the listed
   offsets. Returns 0. */
s32 dnas_menu_exit_rotate_mask(s32 address, s32 end, s32 base, s32 skip_count, s32 *skip_offsets)
{
    for (; address < end; address += sizeof(u32)) {
        if (crypto_id_not_listed(address - base, skip_count, skip_offsets) > 0) {
            u32 word = *(u32 *)address;
            *(u32 *)address = (((word << 13) & 0xFFFFE000) | (word >> 19)) ^ 0x09F8ED17;
        }
    }
    return 0;
}

/* Rotates every word before `end` left by 8, XORs it with 0xA95128C3 and reorders its bytes,
   except the listed offsets. Returns 0. */
s32 dnas_menu_exit_byte_mix(s32 address, s32 end, s32 base, s32 skip_count, s32 *skip_offsets)
{
    for (; address < end; address += sizeof(u32)) {
        if (crypto_id_not_listed(address - base, skip_count, skip_offsets) > 0) {
            u32 word = *(u32 *)address;
            s32 adjusted = ((word << 8) & 0xFFFFFF00) | (word >> 24);
            adjusted ^= 0xA95128C3;
            *(s32 *)address = ((s32)((u32)adjusted << 16) & 0x00FF0000) | ((adjusted >> 8) & 0xFF) |
                             ((s32)((u32)adjusted << 8) & 0xFF000000) | ((adjusted >> 16) & 0xFF00);
        }
    }
    return 0;
}

/* Reorders the bytes of every word before `end`, rotates it left by 13 and by 8 and XORs it with
   0x09F8ED17, except the listed offsets. Returns 0. */
s32 dnas_menu_exit_word_mix(s32 cursor, s32 end, s32 base, s32 skipCount, s32 *skipOffsets)
{
    for (; cursor < end; cursor += sizeof(u32)) {
        if (crypto_id_not_listed(cursor - base, skipCount, skipOffsets) > 0) {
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
