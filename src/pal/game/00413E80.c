/* cflags: @ee296 @eeas -O2 -G0 -fno-strict-aliasing */
/* C adapted from OpenRAC/rac3-decomp func_L39_00517308. */
#include "common.h"

typedef struct {
    char _p0[0x30];
    s32 f30;
    u32 f34;
    s32 f38;
    char _p3C[4];
    s32 (**vt)(void *, s32 *, s32);
} S;

extern s32 func_0040A210(void *, s32, s32 *, s32, s32, s32, s32, s32);
extern s32 func_0040A2A0__pal(void *, s32, s32 *, s32, s32, s32);
extern void *func_00403330(void *, void *, u32);

s32 func_00413E80__pal(S *p, void *dst, u32 *len, u32 max, s32 a4, s32 a5) {
    s32 hdr[2];
    s32 x;
    s32 y;
    s32 r;

    r = func_0040A210(p, p->f30, &x, p->f34, p->f30, p->f38, 0, a5);
    if (r != 0) {
        return r;
    }
    r = func_0040A2A0__pal(p, 0, &y, 0, 0, a5);
    if (r != 0) {
        return r;
    }
    p->f38 = 0;
    r = p->vt[1](p, hdr, x);
    if (r != 0) {
        return r;
    }
    if ((u32)hdr[1] > p->f34 - 11) {
        return 0x20C;
    }
    *len = hdr[1];
    if ((u32)hdr[1] > max) {
        return 0x218;
    }
    func_00403330(dst, (void *)hdr[0], hdr[1]);
    return 0;
}
