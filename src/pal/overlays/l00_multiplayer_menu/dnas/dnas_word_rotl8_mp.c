/* cflags: @ee296 @eeas -O2 -G0 */
/* C adapted from OpenRAC/rac3-decomp func_L39_004BD7A8. */
#include "common.h"
#include "names/pal/levels.h"

extern s32 dnas_offset_not_listed_mp(s32, s32, s32);

/* Rotates every word from word to end left by 8 bits. Words whose offset from base is in the
   skip list are left alone. Returns 0. */
s32 dnas_word_rotl8_mp(s32 p, s32 end, s32 base, s32 n, s32 excluded)
{
    while (p < end) {
        if (dnas_offset_not_listed_mp(p - base, n, excluded) > 0) {
            *(u32 *)p = ((*(u32 *)p << 8) & 0xFFFFFF00) | ((*(u32 *)p >> 24) & 0xFF);
        }
        p += 4;
    }
    return 0;
}
