/* cflags: @ee296 @eeas -O2 -G0 */
/* Ported from rac3-decomp's func_L39_004BD6F8 (src/levels/39_multiplayer_menu/L39_004BD5B8.c, GPL-3.0), the same code in both games. */
#include "common.h"
#include "names/levels.h"

extern s32 dnas_offset_not_listed_mp_2(s32, s32, s32);

/* Rotate eligible words left by 13 before end. Skip listed offsets from
 * base and return zero. */
s32 dnas_word_rotl13_mp_2(s32 word, s32 end, s32 base, s32 count, s32 skip)
{
    while (word < end) {
        if (dnas_offset_not_listed_mp_2(word - base, count, skip) > 0) {
            *(u32 *)word = ((*(u32 *)word << 13) & 0xFFFFE000) | ((*(u32 *)word >> 19) & 0x1FFF);
        }
        word += 4;
    }
    return 0;
}
