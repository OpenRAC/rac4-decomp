/* cflags: @ee296 @eeas -O2 -G0 */
/* C adapted from OpenRAC/rac3-decomp func_L39_004BD6F8. */
#include "common.h"
#include "names/pal/levels.h"

extern s32 dnas_offset_not_listed_mp(s32, s32, s32);

s32 dnas_word_rotl13_mp(s32 p, s32 end, s32 base, s32 n, s32 skip)
{
    while (p < end) {
        if (dnas_offset_not_listed_mp(p - base, n, skip) > 0) {
            *(u32 *)p = ((*(u32 *)p << 13) & 0xFFFFE000) | ((*(u32 *)p >> 19) & 0x1FFF);
        }
        p += 4;
    }
    return 0;
}
