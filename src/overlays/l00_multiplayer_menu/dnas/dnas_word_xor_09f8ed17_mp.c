/* cflags: @ee296 @eeas -O2 -G0 */
#include "common.h"
#include "names/levels.h"

extern s32 dnas_offset_not_listed_mp(s32, s32, s32);

/* XORs every word from word to end with 0x09F8ED17. Words whose offset from base is in the skip
   list are left alone. Returns 0. */
s32 dnas_word_xor_09f8ed17_mp(s32 address, s32 end, s32 base, s32 count, s32 excluded)
{
    while (address < end) {
        if (dnas_offset_not_listed_mp(address - base, count, excluded) > 0) {
            *(s32 *)address ^= 0x9F8ED17;
        }
        address += 4;
    }
    return 0;
}
