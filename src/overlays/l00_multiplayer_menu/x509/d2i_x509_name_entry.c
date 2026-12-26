/* cflags: @ee29 -O2 -G0 -fno-strict-aliasing */
#include "common.h"
#include "names/levels.h"

typedef struct {
    s32 f0;
    void *object;
    void *value;
    s32 set_number;
} X509NameEntry;
typedef struct {
    u8 *cursor;
    s32 f4;
    s32 f8;
    s32 fC;
    s32 f10;
    s32 f14;
    s64 remaining;
    u8 *end;
    u8 *mark;
    u8 **input;
    s32 error_line;
} Asn1ParseContext;
extern X509NameEntry *X509_NAME_ENTRY_new(void);
extern s32 asn1_GetSequence(Asn1ParseContext *, s64 *);
extern void *d2i_asn1_object(void **, u8 **, s64);
extern void *d2i_ASN1_text_string(void **, u8 **, s64);
extern s32 asn1_Finish(Asn1ParseContext *);
extern void asn1_add_error(u8 *, s32);
extern void X509_NAME_ENTRY_free(X509NameEntry *);
extern s32 ERR_put_error(s32, s32, s32, s32, s32);

/* Decodes a name entry (object identifier and text value) from the input, allocating it when
   needed. Returns it, or null after recording an error. */
X509NameEntry *d2i_X509_NAME_ENTRY(X509NameEntry **out_entry, u8 **cursor, s64 length) {
    Asn1ParseContext ctx;
    X509NameEntry *entry = 0;

    ctx.input = cursor;
    ctx.mark = *cursor;
    ctx.f8 = 4;
    if (out_entry == 0 || *out_entry == 0) {
        if ((entry = X509_NAME_ENTRY_new()) == 0) {
            ctx.error_line = 0x3E;
            goto err;
        }
    } else {
        entry = *out_entry;
    }
    ctx.cursor = *cursor;
    ctx.end = (length == 0) ? 0 : (ctx.cursor + length);
    if (!asn1_GetSequence(&ctx, &length)) {
        ctx.error_line = 0x41;
        goto err;
    }
    ctx.mark = ctx.cursor;
    if (d2i_asn1_object(&entry->object, &ctx.cursor, ctx.remaining) == 0) {
        ctx.error_line = 0x42;
        goto err;
    }
    ctx.remaining -= (ctx.cursor - ctx.mark);
    ctx.mark = ctx.cursor;
    if (d2i_ASN1_text_string(&entry->value, &ctx.cursor, ctx.remaining) == 0) {
        ctx.error_line = 0x43;
        goto err;
    }
    ctx.remaining -= (ctx.cursor - ctx.mark);
    entry->set_number = 0;
    if (!asn1_Finish(&ctx)) {
        ctx.error_line = 0x45;
        goto err;
    }
    *cursor = ctx.cursor;
    if (out_entry != 0) {
        *out_entry = entry;
    }
    return entry;
err:
    ERR_put_error(13, 0xA8, ctx.f8, 0, 0);
    asn1_add_error(*cursor, ctx.mark - *cursor);
    if (entry != 0 && (out_entry == 0 || *out_entry != entry)) {
        X509_NAME_ENTRY_free(entry);
    }
    return 0;
}
