/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/pal/game.h"

extern s32 dnas_offset_not_listed_b(s32, s32, s32);

/* Rotates each word in [p, end) by 13 bits when `dnas_offset_not_listed_b` accepts its address. */
s32 dnas_encrypt_step2(s32 p, s32 end, s32 base, s32 a3, s32 a4) {
    for (; p < end; p += 4) {
        if (dnas_offset_not_listed_b(p - base, a3, a4) > 0) {
            s32 v = *(s32 *)p;
            *(s32 *)p = ((v << 13) & -0x2000) | ((u32)v >> 19);
        }
    }
    return 0;
}
