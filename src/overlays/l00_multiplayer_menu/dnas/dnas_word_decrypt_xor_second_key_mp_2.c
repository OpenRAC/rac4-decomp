/* cflags: @ee296 @eeas -O2 -G0 */
/* Ported from rac3-decomp's func_L39_004BD658 (src/levels/39_multiplayer_menu/L39_004BD5B8.c, GPL-3.0), the same code in both games. */
#include "common.h"
#include "names/levels.h"

extern s32 dnas_offset_not_listed_mp_2(s32, s32, s32);

/* Apply the second mask to words before end outside the skip list. Return
 * zero. */
s32 dnas_word_decrypt_xor_second_key_mp_2(s32 word, s32 end, s32 base, s32 count, s32 skip)
{
    while (word < end) {
        if (dnas_offset_not_listed_mp_2(word - base, count, skip) > 0) {
            *(u32 *)word ^= 0xA95128C3;
        }
        word += 4;
    }
    return 0;
}
