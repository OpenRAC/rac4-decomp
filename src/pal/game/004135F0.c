/* cflags: @ee296 @eeas -O2 -G0 */
/* C adapted from OpenRAC/rac3-decomp func_L39_00515A70. */
#include "common.h"

typedef struct { s32 f0, f4, f8, fC, f10, f14, f18; s32 *f1C; s32 *f20; s32 *f24; } S;
extern u8 D_003CD440[];
extern s32 func_00408490(s32, S **, u8 *);
extern s32 func_003FE8B0(s32, s32 **, s32);

s32 func_004135F0__pal(s32 **arg0, s32 arg1) {
    S *src;
    s32 res;
    s32 *dst;

    res = func_00408490(arg1, &src, D_003CD440);
    if (res != 0) {
        return res;
    }
    if (src->f18 != 2) {
        return 0x20F;
    }
    res = func_003FE8B0(arg1, arg0, 0x40);
    if (res != 0) {
        return res;
    }
    dst = *arg0;
    dst[0] = src->f0;
    dst[1] = src->f4;
    dst[2] = src->f8;
    dst[3] = src->fC;
    dst[4] = src->f10;
    dst[5] = src->f14;
    dst[6] = src->f1C[0];
    dst[7] = src->f1C[1];
    dst[8] = src->f1C[2];
    dst[9] = src->f1C[3];
    dst[10] = src->f20[0];
    dst[11] = src->f20[1];
    dst[12] = src->f20[2];
    dst[13] = src->f20[3];
    dst[14] = src->f24[0];
    dst[15] = src->f24[1];
    return res;
}
