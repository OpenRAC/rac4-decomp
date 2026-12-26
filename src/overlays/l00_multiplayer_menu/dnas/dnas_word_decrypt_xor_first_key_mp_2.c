/* cflags: @ee296 @eeas -O2 -G0 */
/* Ported from rac3-decomp's func_L39_004BD5B8 (src/levels/39_multiplayer_menu/L39_004BD5B8.c, GPL-3.0), the same code in both games. */
#include "common.h"
#include "names/levels.h"

extern s32 dnas_offset_not_listed_mp_2(s32, s32, s32);

/* Apply the first mask to words before end except the listed offsets relative
 * to base. Return zero. */
s32 dnas_word_decrypt_xor_first_key_mp_2(s32 word, s32 end, s32 base, s32 count, s32 skip)
{
    while (word < end) {
        if (dnas_offset_not_listed_mp_2(word - base, count, skip) > 0) {
            *(s32 *)word ^= 0x9F8ED17;
        }
        word += 4;
    }
    return 0;
}
