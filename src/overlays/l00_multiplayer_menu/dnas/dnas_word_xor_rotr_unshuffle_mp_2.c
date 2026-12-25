/* cflags: @ee296 @eeas -O2 -G0 */
#include "common.h"
#include "names/levels.h"

extern s32 dnas_offset_not_listed_mp_2(s32, s32, s32);

/* XORs every word from word to end with 0x09F8ED17, rotates it right by 8 and then 13 bits and
   permutes its bytes. Words whose offset from base is in the skip list are left alone. Returns
   0. */
s32 dnas_word_xor_rotr_unshuffle_mp_2(s32 address, s32 end, s32 base, s32 count, s32 excluded)
{
    s32 value;
    s32 cycled, rotated;

    for (; address < end; address += 4) {
        if (dnas_offset_not_listed_mp_2(address - base, count, excluded) > 0) {
            value = *(s32 *)address ^ 0x09F8ED17;
            cycled = ((value >> 8) & 0xFFFFFF) | ((value << 24) & 0xFF000000);
            rotated = ((cycled >> 13) & 0x7FFFF) | ((cycled << 19) & 0xFFF80000);
            *(s32 *)address = (((rotated << 8) & 0xFF00) | ((rotated >> 8) & 0xFF0000)) | (((rotated >> 16) & 0xFF) | ((rotated << 16) & 0xFF000000));
        }
    }
    return 0;
}
