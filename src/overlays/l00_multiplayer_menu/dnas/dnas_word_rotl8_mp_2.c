/* cflags: @ee296 @eeas -O2 -G0 */
#include "common.h"
#include "names/levels.h"

extern s32 dnas_offset_not_listed_mp_2(s32, s32, s32);

/* Rotates every word from word to end left by 8 bits. Words whose offset from base is in the
   skip list are left alone. Returns 0. */
s32 dnas_word_rotl8_mp_2(s32 address, s32 end, s32 base, s32 count, s32 excluded)
{
    while (address < end) {
        if (dnas_offset_not_listed_mp_2(address - base, count, excluded) > 0) {
            *(u32 *)address = ((*(u32 *)address << 8) & 0xFFFFFF00) | ((*(u32 *)address >> 24) & 0xFF);
        }
        address += 4;
    }
    return 0;
}
