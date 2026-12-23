/* cflags: @ee296 @eeas -O2 -G0 */
/* C adapted from OpenRAC/rac3-decomp func_L39_004BDFA0. */
#include "common.h"

extern s32 func_00405CF8(s32, s32, s32);

s32 func_00409B10__pal(s32 p, s32 end, s32 base, s32 a3, s32 a4) {
    s32 v;

    for (; p < end; p += 4) {
        if (func_00405CF8(p - base, a3, a4) > 0) {
            v = *(s32 *)p;
            *(s32 *)p = (((v << 8) & 0xFF00) | ((v >> 8) & 0xFF0000)) | (((v >> 16) & 0xFF) | ((v << 16) & 0xFF000000));
        }
    }
    return 0;
}
