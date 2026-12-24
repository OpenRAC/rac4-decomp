/* cflags: @ee296 @eeas -O2 -G0 */
#include "common.h"

extern s32 func_L00_00565110(s32, s32, s32);

/* Reverse the byte order of every word from p to end that is not in the skip list. */
s32 func_L00_00565D10(s32 p, s32 end, s32 base, s32 a3, s32 a4) {
    s32 v;

    for (; p < end; p += 4) {
        if (func_L00_00565110(p - base, a3, a4) > 0) {
            v = *(s32 *)p;
            *(s32 *)p = (((v << 8) & 0xFF00) | ((v >> 8) & 0xFF0000)) | (((v >> 16) & 0xFF) | ((v << 16) & 0xFF000000));
        }
    }
    return 0;
}
