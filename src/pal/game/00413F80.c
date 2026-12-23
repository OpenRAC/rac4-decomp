/* cflags: @ee296 @eeas -O2 -G0 -fno-strict-aliasing */
/* C adapted from OpenRAC/rac3-decomp func_L39_00517408. */
#include "common.h"

typedef struct {
    s32 ptr;
    u32 len;
} S;

typedef struct {
    s32 f0;
    s32 (*f4)(void *, S *, s32);
} V;

typedef struct {
    u8 _p0[0x30];
    s32 f30;
    u32 f34;
    s32 f38;
    s32 f3C;
    V *f40;
} T;

extern s32 func_0040A210(void *, s32, s32 *, s32, s32, s32, s32, s32);
extern s32 func_0040A2A0__pal(void *, s32, s32 *, s32, s32, s32);
extern void *func_00403330(void *, void *, u32);

s32 func_00413F80__pal(T *p, void *buf, u32 *len, u32 max, s32 a4, s32 a5) {
    S hdr;
    s32 n;
    s32 m;
    s32 r;

    n = *len;
    r = func_0040A210(p, (s32)buf, &n, p->f34, p->f30, p->f38, 0, a5);
    if (r != 0) {
        return r;
    }
    func_00403330((void *)p->f30, buf, n);
    r = func_0040A2A0__pal(p, 0, &m, 0, 0, a5);
    if (r != 0) {
        return r;
    }
    p->f38 = 0;
    r = p->f40->f4(p, &hdr, n);
    if (r != 0) {
        return r;
    }
    if (hdr.len > p->f34 - 11) {
        return 0x20C;
    }
    *len = hdr.len;
    if (hdr.len > max) {
        return 0x218;
    }
    func_00403330(buf, (void *)hdr.ptr, hdr.len);
    return 0;
}
