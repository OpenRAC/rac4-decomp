/* cflags: @ee296 @eeas -O2 -G0 */
#include "common.h"
#include "names/levels.h"

extern s32 dnas_offset_not_listed_mp_2(s32, s32, s32);

/* Permutes the bytes of every word from word to end, XORs it with 0xA95128C3 and rotates it
   right by 8 bits. Words whose offset from base is in the skip list are left alone. Returns 0. */
s32 dnas_word_unshuffle_xor_rotr8_mp_2(s32 address, s32 end, s32 base, s32 count, s32 excluded)
{
    s32 value;
    s32 shuffled;

    for (; address < end; address += 4) {
        if (dnas_offset_not_listed_mp_2(address - base, count, excluded) > 0) {
            value = *(s32 *)address;
            shuffled = (((value << 8) & 0xFF00) | ((value >> 8) & 0xFF0000)) | (((value >> 16) & 0xFF) | ((value << 16) & 0xFF000000));
            shuffled ^= 0xA95128C3;
            *(s32 *)address = ((shuffled >> 8) & 0xFFFFFF) | ((shuffled << 24) & 0xFF000000);
        }
    }
    return 0;
}
