/* cflags: @ee296 @eeas -O2 -G0 */
/* Ported from rac3-decomp's func_L39_004BE078 (src/levels/39_multiplayer_menu/L39_004BD5B8.c, GPL-3.0), the same code in both games. */
#include "common.h"
#include "names/levels.h"

extern s32 dnas_offset_not_listed_mp(s32, s32, s32);

/* Unmask and rotate eligible words before end using the base-relative
 * skip list. Return zero. */
s32 dnas_word_xor_rotr13_mp(s32 word, s32 end, s32 base, s32 count, s32 skip) {
    s32 value;

    for (; word < end; word += 4) {
        if (dnas_offset_not_listed_mp(word - base, count, skip) > 0) {
            value = *(s32 *)word ^ 0x9F8ED17;
            *(s32 *)word = ((value >> 13) & 0x7FFFF) | ((value << 19) & 0xFFF80000);
        }
    }
    return 0;
}
