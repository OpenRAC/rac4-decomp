/* cflags: @ee29 @eeas -O2 -G8 -fno-strict-aliasing */
/* C adapted from OpenRAC/rac3-decomp func_L39_004E2B80. */
#include "common.h"
#include "names/pal/levels.h"

extern s32 bn_num_bits(void *);
extern void *crypto_malloc(s32);
extern s32 func_L00_005386D0(void *, u8 *);
extern void crypto_attr_set(void *, s32, s32, u8 *, s32, s32);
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

/* Answers DH parameter queries: 0x101 copies the prime, generator, public or private value into
   an attribute record, 0x102 returns the algorithm name and 0x103 the prime size in bytes. */
s32 func_L00_0051EE80(C *ctx, s32 cmd, s32 which, O *out) {
    S *dh;
    void *number;
    u8 *bytes;
    s32 length;

    if (ctx == 0 || (dh = ctx->dh) == 0) {
        return 2;
    }
    if (cmd == 0x101) {
        if (out == 0) {
            return 2;
        }
        if (which == 4) {
            number = dh->priv;
        } else if (which == 3 && (dh->flags & 2)) {
            number = dh->pub;
        } else if (which == 1) {
            number = dh->p;
        } else if (which == 2) {
            number = dh->g;
        } else {
            return 2;
        }
        if (number == 0) {
            return 3;
        }
        length = (bn_num_bits(number) + 7) / 8;
        bytes = crypto_malloc(length);
        if (bytes == 0) {
            return 1;
        }
        func_L00_005386D0(number, bytes);
        crypto_attr_set(out, 0x12, which, bytes, length, 0);
        out->f8 = 2;
        out->f14 |= 2;
        return 0;
    } else if (cmd == 0x102) {
        M *entry;

        entry = dh->f64;
        if (entry == 0 || entry->meth == 0) {
            out->f0 = (s32)D_L00_004AE300;
        } else {
            out->f0 = (s32)entry->meth->name;
        }
    } else if (cmd == 0x103) {
        out->f0 = (bn_num_bits(dh->p) + 7) / 8;
    }
    return 0;
}
