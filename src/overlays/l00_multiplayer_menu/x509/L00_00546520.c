/* cflags: @ee29 -O2 -G0 -fno-strict-aliasing */
#include "common.h"
#include "names/levels.h"

typedef struct {
    s32 f0;
    void *f4;
    void *f8;
    s32 fC;
} Type1;
typedef struct {
    u8 *f0;
    s32 f4;
    s32 f8;
    s32 fC;
    s32 f10;
    s32 f14;
    s64 f18;
    u8 *f20;
    u8 *f24;
    u8 **f28;
    s32 f2C;
} Type2;
extern Type1 *X509_NAME_ENTRY_new(void);
extern s32 func_L00_005360B8(Type2 *, s64 *);
extern void *func_L00_00535680(void **, u8 **, s64);
extern void *func_L00_00551DF0(void **, u8 **, s64);
extern s32 asn1_Finish(Type2 *);
extern void asn1_add_error(u8 *, s32);
extern void X509_NAME_ENTRY_free(Type1 *);
extern s32 ERR_put_error(s32, s32, s32, s32, s32);

/* Decodes a name entry (object identifier and text value) from the input, allocating it when
   needed. Returns it, or null after recording an error. */
Type1 *func_L00_00546520(Type1 **out_entry, u8 **cursor, s64 length) {
    Type2 ctx;
    Type1 *entry = 0;

    ctx.f28 = cursor;
    ctx.f24 = *cursor;
    ctx.f8 = 4;
    if (out_entry == 0 || *out_entry == 0) {
        if ((entry = X509_NAME_ENTRY_new()) == 0) {
            ctx.f2C = 0x3E;
            goto err;
        }
    } else {
        entry = *out_entry;
    }
    ctx.f0 = *cursor;
    ctx.f20 = (length == 0) ? 0 : (ctx.f0 + length);
    if (!func_L00_005360B8(&ctx, &length)) {
        ctx.f2C = 0x41;
        goto err;
    }
    ctx.f24 = ctx.f0;
    if (func_L00_00535680(&entry->f4, &ctx.f0, ctx.f18) == 0) {
        ctx.f2C = 0x42;
        goto err;
    }
    ctx.f18 -= (ctx.f0 - ctx.f24);
    ctx.f24 = ctx.f0;
    if (func_L00_00551DF0(&entry->f8, &ctx.f0, ctx.f18) == 0) {
        ctx.f2C = 0x43;
        goto err;
    }
    ctx.f18 -= (ctx.f0 - ctx.f24);
    entry->fC = 0;
    if (!asn1_Finish(&ctx)) {
        ctx.f2C = 0x45;
        goto err;
    }
    *cursor = ctx.f0;
    if (out_entry != 0) {
        *out_entry = entry;
    }
    return entry;
err:
    ERR_put_error(13, 0xA8, ctx.f8, 0, 0);
    asn1_add_error(*cursor, ctx.f24 - *cursor);
    if (entry != 0 && (out_entry == 0 || *out_entry != entry)) {
        X509_NAME_ENTRY_free(entry);
    }
    return 0;
}
