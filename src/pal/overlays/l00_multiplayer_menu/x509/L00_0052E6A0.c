/* cflags: @ee29 -O2 -G0 -fno-strict-aliasing */
#include "common.h"
#include "names/pal/levels.h"

typedef struct {
    s32 num;
    struct Cert **data;
} CertStack;

typedef struct Cert {
    u8 pad0[0x14];
    s32 references;
} Cert;

typedef struct {
    s32 type;
    Cert *cert;
} LookupResult;

struct ChainContext;

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 (*verify)(struct ChainContext *);
    s32 (*report)(s32, struct ChainContext *);
} ChainStore;

typedef struct ChainContext {
    ChainStore *store;
    s32 f4;
    Cert *cert;
    CertStack *untrusted;
    s32 depth;
    s32 f14;
    s32 lastUntrusted;
    CertStack *chain;
    s32 errorDepth;
    s32 error;
    Cert *currentCert;
} ChainContext;

extern const char D_L00_004AFC88[];

extern s32 ERR_put_error(s32 lib, s32 func, s32 reason, s32 file, s32 line);
extern void *func_L00_00508528__pal(void *);
extern s32 func_L00_005081E0(CertStack *, s32);
extern s32 func_L00_004FAFF0(s32 *handle, s32 value, s32 group, const char *file, s32 line);
extern CertStack *sk_dup(CertStack *);
extern u8 *stack_find_by_name(CertStack *, s32);
extern s32 func_L00_00541A70(CertStack *, s32);
extern s32 x509_get_issuer_name(Cert *);
extern s32 func_L00_00508600(Cert *);
extern s32 x509_name_cmp(s32, s32);
extern s32 sk_pop(CertStack *);
extern s32 X509_STORE_get_by_subject(ChainContext *, s32, s32, LookupResult *);
extern void x509_object_free_contents(s32 *);
extern s32 func_L00_00541FE8(s32, CertStack *);
extern s32 internal_verify(ChainContext *);
extern void sk_free(CertStack *);
extern void X509_free(Cert *);
extern s32 func_L00_0052E698(s32, ChainContext *);

/* OpenSSL 0.9.x X509_verify_cert (crypto/x509/x509_vfy.c); reconstructed against PAL retail.
 * Builds the certificate chain of ctx from the untrusted list and the store, reports problems
 * through the store's callback, then verifies the chain. arg is never read; it is kept because
 * the caller (see the US twin's declaration in L00_00517130.c) passes two arguments. */
s32 func_L00_0052E6A0(ChainContext *ctx, s32 arg)
{
    Cert *x;
    Cert *next;
    Cert *selfSigned;
    s32 issuer;
    LookupResult obj;
    s32 depth;
    s32 i;
    s32 ok;
    s32 num;
    s32 (*report)(s32, ChainContext *);
    CertStack *untrusted;

    selfSigned = 0;
    ok = 0;
    untrusted = 0;
    if (ctx->cert == 0) {
        ERR_put_error(0xB, 0xEC, 0x9F, 0, 0);
        return -1;
    }
    report = ctx->store->report;
    if (report == 0) {
        report = func_L00_0052E698;
    }
    if (ctx->chain == 0) {
        if ((ctx->chain = func_L00_00508528__pal(0)) == 0 || !func_L00_005081E0(ctx->chain, (s32)ctx->cert)) {
            ERR_put_error(0xB, 0xEC, 0x21, 0, 0);
            goto end;
        }
        func_L00_004FAFF0(&ctx->cert->references, 1, 3, D_L00_004AFC88, 0x5C);
        ctx->lastUntrusted = 1;
    }
    if (ctx->untrusted != 0 && (untrusted = sk_dup(ctx->untrusted)) == 0) {
        ERR_put_error(0xB, 0xEC, 0x21, 0, 0);
        goto end;
    }

    num = ctx->chain->num;
    x = ctx->chain->data[num - 1];
    depth = ctx->depth;

    /* Extend the chain from the untrusted certificates. */
    while (num < depth) {
        issuer = x509_get_issuer_name(x);
        if (x509_name_cmp(func_L00_00508600(x), issuer) == 0) {
            break;
        }
        if (ctx->untrusted != 0) {
            next = (Cert *)stack_find_by_name(untrusted, issuer);
            if (next != 0) {
                if (!func_L00_005081E0(ctx->chain, (s32)next)) {
                    ERR_put_error(0xB, 0xEC, 0x21, 0, 0);
                    goto end;
                }
                func_L00_004FAFF0(&next->references, 1, 3, D_L00_004AFC88, 0x81);
                func_L00_00541A70(untrusted, (s32)next);
                ctx->lastUntrusted++;
                x = next;
                num++;
                continue;
            }
        }
        break;
    }

    i = ctx->chain->num;
    x = ctx->chain->data[i - 1];
    if (x509_name_cmp(func_L00_00508600(x), x509_get_issuer_name(x)) == 0) {
        if (ctx->chain->num == 1) {
            ctx->error = 0x12;
            ctx->currentCert = x;
            ctx->errorDepth = i - 1;
            ok = report(0, ctx);
            if (ok == 0) {
                goto end;
            }
        } else {
            selfSigned = (Cert *)sk_pop(ctx->chain);
            ctx->lastUntrusted--;
            num--;
            x = ctx->chain->data[num - 1];
        }
    }

    /* Extend the chain from the store. */
    while (num < depth) {
        issuer = x509_get_issuer_name(x);
        if (x509_name_cmp(func_L00_00508600(x), issuer) == 0) {
            break;
        }
        ok = X509_STORE_get_by_subject(ctx, 1, issuer, &obj);
        if (ok != 1) {
            if (ok == -1) {
                x509_object_free_contents((s32 *)&obj);
                ERR_put_error(0xB, 0xEC, 0xA0, 0, 0);
                return ok;
            }
            if (ok != 0) {
                x509_object_free_contents((s32 *)&obj);
                return ok;
            }
            break;
        }
        x = obj.cert;
        if (!func_L00_005081E0(ctx->chain, (s32)x)) {
            x509_object_free_contents((s32 *)&obj);
            ERR_put_error(0xB, 0xEC, 0x21, 0, 0);
            return 0;
        }
        num++;
    }

    issuer = x509_get_issuer_name(x);
    if (x509_name_cmp(func_L00_00508600(x), issuer) != 0) {
        if (selfSigned == 0 || x509_name_cmp(func_L00_00508600(selfSigned), issuer) != 0) {
            if (ctx->lastUntrusted >= num) {
                ctx->error = 0x14;
            } else {
                ctx->error = 2;
            }
            ctx->currentCert = x;
        } else {
            func_L00_005081E0(ctx->chain, (s32)selfSigned);
            num++;
            ctx->lastUntrusted = num;
            ctx->currentCert = selfSigned;
            ctx->error = 0x13;
            selfSigned = 0;
        }
        ctx->errorDepth = num - 1;
        ok = report(0, ctx);
        if (ok == 0) {
            goto end;
        }
    }

    func_L00_00541FE8(0, ctx->chain);
    if (ctx->store->verify != 0) {
        ok = ctx->store->verify(ctx);
    } else {
        ok = internal_verify(ctx);
    }
    if (0) {
    end:
        func_L00_00541FE8(0, ctx->chain);
    }
    if (untrusted != 0) {
        sk_free(untrusted);
    }
    if (selfSigned != 0) {
        X509_free(selfSigned);
    }
    return ok;
}
