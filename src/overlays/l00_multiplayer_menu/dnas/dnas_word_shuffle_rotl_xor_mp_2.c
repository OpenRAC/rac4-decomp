/* cflags: @ee296 @eeas -O2 -G0 */
/* Ported from rac3-decomp's func_L39_004F8030 (src/levels/39_multiplayer_menu/L39_004F62B0.c, GPL-3.0), the same code in both games. */
#include "common.h"
#include "names/levels.h"

extern s32 dnas_offset_not_listed_mp_2(s32, s32, s32);

/* Step 7 of the DNAS block cipher, encrypt direction: permutes the bytes, rotates left by 13, rotates left by 8, then xors with 0x09F8ED17. It applies to each word of [word, limit) except the ones the block's key table leaves alone (`dnas_offset_not_listed_mp_2` says which, from the offset to block_base, skip_count and skip_list). The words are the code of a protected block.
 * Parameters: word is the first word, limit the end, block_base the address the key table offsets count from, skip_count and skip_list the key table entry. Returns 0. */
s32 dnas_word_shuffle_rotl_xor_mp_2(s32 word, s32 limit, s32 block_base, s32 skip_count, s32 skip_list)
{
    s32 w;
    u32 x, y, z;

    for (; word < limit; word += 4) {
        if (dnas_offset_not_listed_mp_2(word - block_base, skip_count, skip_list) > 0) {
            w = *(s32 *)word;
            x = ((w << 16) & 0xFF0000) | ((w >> 8) & 0xFF) | ((w << 8) & 0xFF000000) | ((w >> 16) & 0xFF00);
            y = ((x << 13) & 0xFFFFE000) | (x >> 19);
            z = ((y << 8) & 0xFFFFFF00) | (y >> 24);
            *(s32 *)word = z ^ 0x09F8ED17;
        }
    }
    return 0;
}
