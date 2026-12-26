/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/levels.h"

typedef struct Ctx Ctx;
typedef s32 (*Cb)(s32, Ctx *);

typedef struct {
    s32 pad[4];
    Cb cb;
} Cfg;

typedef struct {
    s32 pad[4];
    s32 done;
} Item;

typedef struct {
    s32 count;
    s32 items;
} List;

struct Ctx {
    Cfg *cfg;
    s32 pad[6];
    List *list;
    s32 idx;
    s32 code;
    Item *item;
};

extern u8 x509_verify_default_callback[];
extern u8 func_L00_0052E194[];
s32 func_0052D4A0(Item *);
s32 func_0052D728(Item *);
s32 x509_get_subject_name(Item *);
s32 x509_name_cmp(s32, s32);
s32 x509_get_pubkey(Item *);
s32 x509_get_not_before(Item *);
s32 X509_verify(Item *, s32);
s32 x509_cmp_current_time(s32);

/* Walks the certificate chain from the top down, checking each signature and validity period and
   calling the verify callback with each result. Returns 1, or 0 once the callback rejects. */
s32 internal_verify(Ctx *ctx) {
    Cb callback;
    List *list;
    s32 idx;
    Item *issuer;
    Item *subject;
    s32 a;
    s32 r;
    s32 ok;

    callback = ctx->cfg->cb;
    list = ctx->list;
    if (callback == NULL) {
        callback = (Cb)(x509_verify_default_callback);
    }
    idx = list->count;
    idx = ctx->idx = idx - 1;
    issuer = ((Item **)list->items)[idx];
    a = x509_get_subject_name(issuer);
    a = x509_name_cmp(a, func_0052D4A0(issuer));
    if (!a) {
        subject = issuer;
    } else {
        if (idx <= 0) {
            ctx->item = issuer;
            ctx->code = 0x15;
            return callback(0, ctx);
        }
        idx--;
        ctx->idx = idx;
        subject = ((Item **)ctx->list->items)[idx];
    }
    while (idx >= 0) {
        ctx->idx = idx;
        if (subject->done == 0) {
            r = x509_get_pubkey(issuer);
            if (r == 0) {
                ctx->item = issuer;
                ctx->code = 6;
                ok = callback(0, ctx);
                if (!ok) {
                    goto out;
                }
            }
            if (X509_verify(subject, r) <= 0) {
                ctx->item = subject;
                ctx->code = 7;
                ok = callback(0, ctx);
                if (!ok) {
                    goto out;
                }
            }
            r = x509_cmp_current_time(x509_get_not_before(subject));
            if (r == 0) {
                ctx->item = subject;
                ctx->code = 0xD;
                ok = callback(0, ctx);
                if (!ok) {
                    goto out;
                }
            }
            if (r > 0) {
                ctx->item = subject;
                ctx->code = 9;
                ok = callback(0, ctx);
                if (!ok) {
                    goto out;
                }
            }
            subject->done = 1;
        }
        r = x509_cmp_current_time(func_0052D728(subject));
        if (r == 0) {
            ctx->item = subject;
            ctx->code = 0xE;
            ok = callback(0, ctx);
            if (!ok) {
                goto out;
            }
        }
        if (r < 0) {
            ctx->item = subject;
            ctx->code = 0xA;
            ok = callback(0, ctx);
            if (!ok) {
                goto out;
            }
        }
        ctx->item = subject;
        ok = callback(1, ctx);
        if (!ok) {
            goto out;
        }
        idx--;
        if (idx < 0) {
            break;
        }
        issuer = subject;
        subject = ((Item **)ctx->list->items)[idx];
    }
    ok = 1;
out:
    return ok;
}
