/* cflags: @ee296 @eeas -O2 -G0 -fno-strict-aliasing */
/* C adapted from OpenRAC/rac3-decomp func_L39_00515778. */
#include "common.h"

typedef struct {
    s32 f0, f4, f8, fC, f10, f14;
    s32 f18;
    s32 *f1C, *f20, *f24;
} S;

typedef struct { u8 *s; s32 len; } E;

typedef struct {
    E f0, f8, f10;
    s32 f18;
    E *f1C, *f20, *f24;
} K;

extern void *func_004033B0(s32);
extern void func_00403440(void *);
extern s32 func_003FE8B0(void *, void *, s32);
extern s32 func_003FE6F0(void *, void *, void *);
extern u8 D_003CD440[];

s32 func_00413168__pal(u8 *dst, u8 *src, u8 *base, u8 **fields, u32 n, void *ctx);

s32 func_004132F8__pal(void *ctx, S *arg) {
    K *s = (K *)arg;
    K *p = 0;
    E **a;
    E **b = 0;
    s32 r;
    s32 n = s->f18 * 3 + 2;
    s32 i, j, off;

    while ((r = 0x206, (a = func_004033B0(n * 4)) != 0) && (b = func_004033B0(n * 4)) != 0
           && (r = func_003FE8B0(ctx, &p, 0x28)) == 0) {
        if ((r = func_003FE8B0(ctx, &p->f1C, s->f18 * 8)) != 0) break;
        if ((r = func_003FE8B0(ctx, &p->f20, s->f18 * 8)) != 0) break;
        if ((r = func_003FE8B0(ctx, &p->f24, (s->f18 - 1) << 3)) != 0) break;
        a[0] = &s->f0;
        a[1] = &s->f8;
        a[2] = &s->f10;
        b[0] = &p->f0;
        b[1] = &p->f8;
        b[2] = &p->f10;
        i = 3;
        j = 0;
        for (;;) {
            off = j * 8;
            a[i] = (E *)((u8 *)s->f1C + off);
            b[i] = (E *)((u8 *)p->f1C + off);
            a[i + s->f18] = (E *)((u8 *)s->f20 + off);
            b[i + s->f18] = (E *)((u8 *)p->f20 + off);
            if (j == s->f18 - 1) break;
            a[s->f18 * 2 + i] = (E *)((u8 *)s->f24 + off);
            b[s->f18 * 2 + i] = (E *)((u8 *)p->f24 + off);
            i++;
            j++;
        }
        p->f18 = s->f18;
        for (i = 0; i < n; i++) {
            if ((r = func_00413168__pal((u8 *)b[i], (u8 *)a[i], (u8 *)a[0], (u8 **)a, 1, ctx)) != 0) break;
        }
        break;
    }
    func_00403440(a);
    func_00403440(b);
    if (r != 0) return r;
    return func_003FE6F0(ctx, D_003CD440, p);
}
