/* cflags: @ee29 @eeas -O2 -G8 -fno-strict-aliasing */
/* C adapted from OpenRAC/rac3-decomp func_L39_004E2B80. */
#include "common.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"

extern s32 bn_num_bits(void *);
extern void *crypto_malloc_ntsc(s32);
extern s32 BN_bn2bin(void *, u8 *);
extern void crypto_attr_set(void *, s32, s32, u8 *, s32, s32);
extern char dh_default_algorithm_name[];

typedef struct MethodInfo {
    u8 pad0[4];
    char *name;
} MethodInfo;

typedef struct MethodEntry {
    MethodInfo *meth;
} MethodEntry;

typedef struct DhKey {
    u8 pad0[4];
    u32 flags;
    s32 bits;
    u8 p[0x14];
    u8 g[0x14];
    u8 pub[0x14];
    u8 priv[0x14];
    void *f5C;
    u8 pad60[4];
    struct MethodEntry *method_entry;
} DhKey;

typedef struct DhContext {
    u8 pad0[8];
    DhKey *dh;
} DhContext;

typedef struct AttributeRecord {
    s32 answer;
    u8 pad4[4];
    s32 f8;
    u8 padC[8];
    u32 flags;
} AttributeRecord;

/* Answers DH parameter queries: 0x101 copies the prime, generator, public or private value into
   an attribute record, 0x102 returns the algorithm name and 0x103 the prime size in bytes. */
s32 dh_method_get_param(DhContext *ctx, s32 cmd, s32 which, AttributeRecord *out) {
    DhKey *dh;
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
        bytes = crypto_malloc_ntsc(length);
        if (bytes == 0) {
            return 1;
        }
        BN_bn2bin(number, bytes);
        crypto_attr_set(out, 0x12, which, bytes, length, 0);
        out->f8 = 2;
        out->flags |= 2;
        return 0;
    } else if (cmd == 0x102) {
        MethodEntry *entry;

        entry = dh->method_entry;
        if (entry == 0 || entry->meth == 0) {
            out->answer = (s32)dh_default_algorithm_name;
        } else {
            out->answer = (s32)entry->meth->name;
        }
    } else if (cmd == 0x103) {
        out->answer = (bn_num_bits(dh->p) + 7) / 8;
    }
    return 0;
}
