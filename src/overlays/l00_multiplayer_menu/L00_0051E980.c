/* cflags: @ee29 @eeas -O2 -G8 -fno-strict-aliasing */
/* C adapted from OpenRAC/rac3-decomp func_L39_004E2B80. */
#include "common.h"

extern s32 func_L00_00537F68(void *);
extern void *func_L00_004FACD8(s32);
extern s32 func_L00_005386D0(void *, u8 *);
extern void func_L00_00520378(void *, s32, s32, u8 *, s32, s32);
extern char D_L00_004AE300[];

typedef struct N {
    u8 pad0[4];
    char *name;
} N;

typedef struct M {
    N *meth;
} M;

typedef struct S {
    u8 pad0[4];
    u32 flags;
    s32 bits;
    u8 p[0x14];
    u8 g[0x14];
    u8 pub[0x14];
    u8 priv[0x14];
    void *f5C;
    u8 pad60[4];
    struct M *f64;
} S;

typedef struct C {
    u8 pad0[8];
    S *dh;
} C;

typedef struct O {
    s32 f0;
    u8 pad4[4];
    s32 f8;
    u8 padC[8];
    u32 f14;
} O;

s32 func_L00_0051E980(C *ctx, s32 cmd, s32 which, O *out) {
    S *dh;
    void *bn;
    u8 *buf;
    s32 len;

    if (ctx == 0 || (dh = ctx->dh) == 0) {
        return 2;
    }
    if (cmd == 0x101) {
        if (out == 0) {
            return 2;
        }
        if (which == 4) {
            bn = dh->priv;
        } else if (which == 3 && (dh->flags & 2)) {
            bn = dh->pub;
        } else if (which == 1) {
            bn = dh->p;
        } else if (which == 2) {
            bn = dh->g;
        } else {
            return 2;
        }
        if (bn == 0) {
            return 3;
        }
        len = (func_L00_00537F68(bn) + 7) / 8;
        buf = func_L00_004FACD8(len);
        if (buf == 0) {
            return 1;
        }
        func_L00_005386D0(bn, buf);
        func_L00_00520378(out, 0x12, which, buf, len, 0);
        out->f8 = 2;
        out->f14 |= 2;
        return 0;
    } else if (cmd == 0x102) {
        M *m;

        m = dh->f64;
        if (m == 0 || m->meth == 0) {
            out->f0 = (s32)D_L00_004AE300;
        } else {
            out->f0 = (s32)m->meth->name;
        }
    } else if (cmd == 0x103) {
        out->f0 = (func_L00_00537F68(dh->p) + 7) / 8;
    }
    return 0;
}
