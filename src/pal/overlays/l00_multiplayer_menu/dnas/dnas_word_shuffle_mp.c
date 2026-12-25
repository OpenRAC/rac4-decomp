/* cflags: @ee296 @eeas -O2 -G0 */
/* C adapted from OpenRAC/rac3-decomp func_L39_004BD858. */
#include "common.h"
#include "names/pal/levels.h"

extern s32 dnas_offset_not_listed_mp(s32, s32, s32);

/* Permutes the bytes of every word from word to end (byte 0 moves to 2, 1 to 0, 2 to 3, 3 to 1).
   Words whose offset from base is in the skip list are left alone. Returns 0. */
s32 dnas_word_shuffle_mp(s32 p, s32 end, s32 base, s32 a3, s32 a4) {
    s32 v;

    for (; p < end; p += 4) {
        if (dnas_offset_not_listed_mp(p - base, a3, a4) > 0) {
            v = *(s32 *)p;
            *(s32 *)p = ((v << 16) & 0xFF0000) | ((v >> 8) & 0xFF) | ((v << 8) & 0xFF000000) | ((v >> 16) & 0xFF00);
        }
    }
    return 0;
}
