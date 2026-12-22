/* C adapted from OpenRAC/rac3-decomp func_00399538. */
#include "common.h"
#include "vu0.h"

typedef struct { s32 f0; s16 width; s16 height; s16 count; s16 cbp; s16 mip0; s16 mip1; } T;
typedef struct { u8 p0[0x10]; s32 x10; u8 p14[0x18]; s32 x2C; u8 p30[0x14]; s32 x44; } S;
extern S D_001DFCF0;
extern unsigned long D_00241CE0[];
extern unsigned long D_00241CF8[];

static __inline__ s32 log2dim(s32 x) {
    return 30 - plzcw_asm(x);
}

void func_00462608(unsigned long *p, T *t, s32 a, s32 b, s32 c, s32 d, s32 idx) {
    S *r = &D_001DFCF0;
    s32 bw64, bw128, tw, th, base, mip1, cbp, mip0, n;
    unsigned long *q;

    bw64 = t->width >> 6;
    bw128 = t->width >> 7;
    if (bw64 <= 0) bw64 = 1;
    if (bw128 <= 0) bw128 = 1;
    tw = log2dim(t->width);
    th = log2dim(t->height);
    base = r->x2C >> 8;
    cbp = t->cbp + base;
    mip0 = t->mip0 + base;
    mip1 = t->mip1 + base;
    n = t->count;
    if (idx >= 0) {
        if (n == 0) {
            unsigned long w0, w1;
            s32 tbp = t->f0;
            tbp = (r->x44 + tbp * 4) >> 8;
            {
                unsigned long v = (unsigned long)b << 6;
                unsigned long u = ((unsigned long)a << 32) | 0x20;
                p[0] = v | u;
            }
            p += 2;
            p[0] = c | ((unsigned long)d << 2) | ((unsigned long)idx << 24);
            p += 2;
            {
                unsigned long adr;
                w0 = ((((unsigned long)tbp | ((unsigned long)bw64 << 14)) | ((unsigned long)0x1B << 20)) | ((unsigned long)tw << 26)) | ((unsigned long)th << 30);
                adr = ((unsigned long)cbp << 37) | ((unsigned long)0x8000 << 19);
                w0 |= adr;
                w0 |= (unsigned long)-1 << 63;
            }
            w1 = 0x40000400004000;
            p[0] = w0;
            p[2] = w1;
        } else {
            unsigned long w0, w1;
            unsigned long filter, hdr, fmt, adr, madr;
            filter = ((unsigned long)b << 6) | 0x20;
            hdr = ((unsigned long)(n - 1) << 2) | filter;
            hdr |= (unsigned long)a << 32;
            p[0] = hdr;
            p += 2;
            p[0] = c | ((unsigned long)d << 2) | ((unsigned long)idx << 24);
            p += 2;
            fmt = ((unsigned long)tw << 26) | 0x1300000;
            w0 = (((unsigned long)bw64 << 14) | fmt) | ((unsigned long)th << 30);
            adr = ((unsigned long)0x8000 << 19) | ((unsigned long)cbp << 37);
            w1 = ((unsigned long)bw128 << 14) | ((unsigned long)mip0 << 20);
            madr = ((unsigned long)mip1 << 40) | ((unsigned long)0x8000 << 19);
            w1 |= madr;
            w0 |= adr;
            w0 |= (unsigned long)-1 << 63;
            w1 |= (unsigned long)0x8000 << 39;
            p[0] = w0;
            p[2] = w1;
        }
    } else if (idx < -1) {
        q = D_00241CE0;
        if (idx == -3) q = D_00241CF8;
        {
            unsigned long v = (unsigned long)b << 6;
            unsigned long u = ((unsigned long)a << 32) | 0x20;
            p[0] = v | u;
        }
        p += 2;
        p[0] = 5;
        p += 2;
        p[0] = q[0];
        p[2] = q[2];
    } else {
        {
            unsigned long v = (unsigned long)b << 6;
            unsigned long u = ((unsigned long)a << 32) | 0x20;
            p[0] = v | u;
        }
        p += 2;
        p[0] = 5;
        p += 2;
        p[0] = (r->x10 >> 8) | 0xC004000 | 0x80000004C0000000UL;
        p[2] = 0;
    }
}
