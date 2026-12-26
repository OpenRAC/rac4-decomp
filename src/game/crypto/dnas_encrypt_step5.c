/* cflags: @ee296 @eeas -O2 -G0 -fno-strict-aliasing */
#include "common.h"
#include "names/game.h"

extern s32 dnas_offset_not_listed_b(s32, s32, s32 *);

/* Rotates and masks the words selected by the offset list. */
s32 dnas_encrypt_step5(s32 word, s32 end, s32 base, s32 count, s32 *skip)
{
    for (; word < end; word += 4) {
        if (dnas_offset_not_listed_b(word - base, count, skip) > 0) {
            *(u32 *)word = (((*(u32 *)word << 13) & 0xFFFFE000) | (*(u32 *)word >> 19)) ^ 0x9F8ED17;
        }
    }
    return 0;
}
