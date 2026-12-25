/* cflags: @ee29 @eeas -O2 -G8 -fno-strict-aliasing */
/* C adapted from rac3 func_L39_004C46A8 (L39); names from relocations vs retail. */
#include "common.h"
#include "names/levels.h"



typedef struct {
    char _p0[0x50];
    u64 (*f50)(void);
} A_004C43D8;

typedef struct {
    A_004C43D8 *f0;
    char _p4[0x10 - 0x4];
    s32 *f10;
    s32 f14;
    s32 f18;
    s32 f1C;
    u64 f20;
    s32 f28;
    s32 f2C;
    s32 f30;
    char _p34[0x38 - 0x34];
    u64 f38;
    s32 f40;
    s32 f44;
    s32 f48;
    char f4C[0x78 - 0x4C];
    s32 f78;
    s32 f7C;
    s32 f80;
    s32 f84;
    s32 f88;
    s32 f8C;
    s32 f90;
    s32 f94;
    s32 f98;
    s32 f9C;
    s32 fA0;
    s32 fA4;
    s32 fA8;
    s32 fAC;
    s32 fB0;
    char _pB4[0xD8 - 0xB4];
    s32 fD8;
    s32 fDC;
    void *fE0;
    char _pE4[0xF8 - 0xE4];
    char fF8[0x100 - 0xF8];
    s32 f100;
    s32 f104;
    s32 f108;
    s32 f10C;
    s32 f110;
    s32 f114;
    s32 f118;
    char _p11C[0x120 - 0x11C];
} S_004C43D8;

typedef struct {
    char _p0[0x8];
    s32 f8;
} G_004C43D8;

extern G_004C43D8 *func_L00_00507D60(void);

extern void SSL_CTX_free(S_004C43D8 *);

/* OpenSSL SSL_CTX_free (ssl_lib.c); the ex_data method comes from SSL-C's global context */
extern char D_004ACB70[];
extern s32 func_L00_004FAAF0(void *, s32, s32, char *, s32);
extern void crypto_free_ex_data(s32, void *, void *);
extern void func_L00_00507AF0();
extern void func_L00_004F89B0(void *);
extern void func_004F7ED8(void *);
extern void sk_free(void *);
extern void ssl_cert_free(void *);
extern void func_L00_00508310(void *, void *);
extern void D_004F7C28();
extern void ssl_dispatch_cert_free();
extern void crypto_free(void *);

/* Drops a reference to the context; when none is left, flushes its session cache and frees its
   stores, lists, certificate and the context. */
void SSL_CTX_free(S_004C43D8 *ctx) {
    s32 i;
    s32 g;

    g = func_L00_00507D60()->f8;
    if (ctx == 0) {
        return;
    }
    i = func_L00_004FAAF0(&ctx->f78, -1, 0xC, D_004ACB70, 0x5D5);
    if (i > 0) {
        return;
    }
    crypto_free_ex_data(g, ctx, ctx->fF8);
    if (ctx->f1C != 0) {
        func_L00_00507AF0(ctx, 0);
        func_L00_004F89B0((void *)ctx->f1C);
    }
    if (ctx->f18 != 0) {
        func_004F7ED8((void *)ctx->f18);
    }
    if (ctx->f10 != 0) {
        sk_free(ctx->f10);
    }
    if (ctx->f14 != 0) {
        sk_free((void *)ctx->f14);
    }
    if (ctx->fA0 != 0) {
        ssl_cert_free((void *)ctx->fA0);
    }
    if (ctx->fE0 != 0) {
        func_L00_00508310(ctx->fE0, D_004F7C28);
    }
    if (ctx->f110 != 0) {
        func_L00_00508310((void *)ctx->f110, ssl_dispatch_cert_free);
    }
    crypto_free(ctx);
}
