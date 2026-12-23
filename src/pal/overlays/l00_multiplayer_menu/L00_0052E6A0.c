/* cflags: @ee29 -O2 -G0 -fno-strict-aliasing */
#include "common.h"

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

extern s32 func_L00_004F84C8(s32 lib, s32 func, s32 reason, s32 file, s32 line);
extern void *func_L00_00508528__pal(void *);
extern s32 func_L00_005081E0(CertStack *, s32);
extern s32 func_L00_004FAFF0(s32 *handle, s32 value, s32 group, const char *file, s32 line);
extern CertStack *func_L00_00508490(CertStack *);
extern u8 *func_L00_00541AD0(CertStack *, s32);
extern s32 func_L00_00541A70(CertStack *, s32);
extern s32 func_L00_0052D9A0(Cert *);
extern s32 func_L00_00508600(Cert *);
extern s32 func_L00_0052D4C0(s32, s32);
extern s32 func_L00_00508208(CertStack *);
extern s32 func_L00_0052D9B8(ChainContext *, s32, s32, LookupResult *);
extern void func_L00_005422B8(s32 *);
extern s32 func_L00_00541FE8(s32, CertStack *);
extern s32 func_L00_0052E668(ChainContext *);
extern void func_L00_00508838(CertStack *);
extern void func_L00_00530618(Cert *);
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
        func_L00_004F84C8(0xB, 0xEC, 0x9F, 0, 0);
        return -1;
    }
    report = ctx->store->report;
    if (report == 0) {
        report = func_L00_0052E698;
    }
    if (ctx->chain == 0) {
        if ((ctx->chain = func_L00_00508528__pal(0)) == 0 || !func_L00_005081E0(ctx->chain, (s32)ctx->cert)) {
            func_L00_004F84C8(0xB, 0xEC, 0x21, 0, 0);
            goto end;
        }
        func_L00_004FAFF0(&ctx->cert->references, 1, 3, D_L00_004AFC88, 0x5C);
        ctx->lastUntrusted = 1;
    }
    if (ctx->untrusted != 0 && (untrusted = func_L00_00508490(ctx->untrusted)) == 0) {
        func_L00_004F84C8(0xB, 0xEC, 0x21, 0, 0);
        goto end;
    }

    num = ctx->chain->num;
    x = ctx->chain->data[num - 1];
    depth = ctx->depth;

    /* Extend the chain from the untrusted certificates. */
    while (num < depth) {
        issuer = func_L00_0052D9A0(x);
        if (func_L00_0052D4C0(func_L00_00508600(x), issuer) == 0) {
            break;
        }
        if (ctx->untrusted != 0) {
            next = (Cert *)func_L00_00541AD0(untrusted, issuer);
            if (next != 0) {
                if (!func_L00_005081E0(ctx->chain, (s32)next)) {
                    func_L00_004F84C8(0xB, 0xEC, 0x21, 0, 0);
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
    if (func_L00_0052D4C0(func_L00_00508600(x), func_L00_0052D9A0(x)) == 0) {
        if (ctx->chain->num == 1) {
            ctx->error = 0x12;
            ctx->currentCert = x;
            ctx->errorDepth = i - 1;
            ok = report(0, ctx);
            if (ok == 0) {
                goto end;
            }
        } else {
            selfSigned = (Cert *)func_L00_00508208(ctx->chain);
            ctx->lastUntrusted--;
            num--;
            x = ctx->chain->data[num - 1];
        }
    }

    /* Extend the chain from the store. */
    while (num < depth) {
        issuer = func_L00_0052D9A0(x);
        if (func_L00_0052D4C0(func_L00_00508600(x), issuer) == 0) {
            break;
        }
        ok = func_L00_0052D9B8(ctx, 1, issuer, &obj);
        if (ok != 1) {
            if (ok == -1) {
                func_L00_005422B8((s32 *)&obj);
                func_L00_004F84C8(0xB, 0xEC, 0xA0, 0, 0);
                return ok;
            }
            if (ok != 0) {
                func_L00_005422B8((s32 *)&obj);
                return ok;
            }
            break;
        }
        x = obj.cert;
        if (!func_L00_005081E0(ctx->chain, (s32)x)) {
            func_L00_005422B8((s32 *)&obj);
            func_L00_004F84C8(0xB, 0xEC, 0x21, 0, 0);
            return 0;
        }
        num++;
    }

    issuer = func_L00_0052D9A0(x);
    if (func_L00_0052D4C0(func_L00_00508600(x), issuer) != 0) {
        if (selfSigned == 0 || func_L00_0052D4C0(func_L00_00508600(selfSigned), issuer) != 0) {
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
        ok = func_L00_0052E668(ctx);
    }
    if (0) {
    end:
        func_L00_00541FE8(0, ctx->chain);
    }
    if (untrusted != 0) {
        func_L00_00508838(untrusted);
    }
    if (selfSigned != 0) {
        func_L00_00530618(selfSigned);
    }
    return ok;
}
