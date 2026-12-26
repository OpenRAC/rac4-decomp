/* cflags: @ee29 -O2 -G8 -fno-strict-aliasing */
#include "common.h"
#include "names/core.h"
#include "names/level_00.h"
#include "names/levels.h"

/* Adapted from OpenRAC/rac3-decomp 5ba01ef347dc45bc973e5e06170416cf52729c35,
 * src/levels/39_multiplayer_menu/Type1.c (func_L39_004C43D8). */
/* Best: ee29check.sh 155 diff, but all of it is one shifted instruction: retail loads arg0->f50
 * (lw $v0,0x50($s1)) after the first stores to p and leaves jalr with a nop delay slot; ours hoists
 * the load above the stores into the jalr delay. Everything else lines up (gotos fail/cleanup
 * are the original error-macro shape). Tried p->f0->f50, an s32 field with a cast (worse). */
typedef struct {
    char _p0[0x50];
    u64 (*get_default_timeout)(void);
} Type2;
typedef struct {
    Type2 *method;
    char _p4[0x10 - 0x4];
    s32 *cipher_list;
    s32 sorted_cipher_list;
    s32 cert_store;
    s32 sessions;
    u64 session_cache_size;
    s32 f28;
    s32 f2C;
    s32 session_cache_mode;
    char _p34[0x38 - 0x34];
    u64 session_timeout;
    s32 f40;
    s32 f44;
    s32 f48;
    char f4C[0x78 - 0x4C];
    s32 references;
    s32 f7C;
    s32 f80;
    s32 f84;
    s32 f88;
    s32 f8C;
    s32 f90;
    s32 f94;
    s32 f98;
    s32 f9C;
    s32 cert;
    s32 fA4;
    s32 fA8;
    s32 fAC;
    s32 fB0;
    char _pB4[0xD8 - 0xB4];
    s32 fD8;
    s32 fDC;
    void *client_ca_names;
    char _pE4[0xF8 - 0xE4];
    char ex_data[0x100 - 0xF8];
    s32 ssl2_md5_digest;
    s32 md5_digest;
    s32 sha1_digest;
    s32 dsa_sha1_digest;
    s32 f110;
    s32 f114;
    s32 f118;
    char _p11C[0x120 - 0x11C];
} Type3;
typedef struct {
    char _p0[0x8];
    s32 f8;
} Type4;

extern char D_00528600[];
extern char D_00528630[];
extern char str_all_adh_rc4_rsa_high_medium[];
extern char str_ssl2_md5_2[];
extern char str_ssl3_md5_2[];
extern char str_ssl3_sha1_2[];
extern char str_dsa_sha1[];
extern Type4 *func_L00_00507D60(void);
extern void ERR_put_error(s32, s32, s32, void *, s32);
extern void *sk_new(void *);
extern void *crypto_malloc(s32);
extern void * libc_memset(void *, s32, s32);
extern s32 ssl_cert_new(void);
extern s32 lh_new(void *, void *);
extern s32 ssl_dispatch_store_new(void);
extern s32 ssl_get_ex_data_x509_store_ctx_idx(void);
extern void ssl_create_cipher_list(Type2 *, s32 **, s32 *, char *);
extern s32 obj_name_get_digest(char *);
extern s32 ssl_test_algorithms(s32);
extern void crypto_new_ex_data(s32, Type3 *, void *);
extern void SSL_CTX_free(Type3 *);

/* Creates an SSL context for a method: defaults, session cache, certificate container, cipher
   list and digests. Returns it, or null after reporting an error. */
Type3 *ssl_ctx_new(Type2 *method) {
    Type3 *ctx;
    s32 g;

    g = func_L00_00507D60()->f8;
    if (method == 0) {
        ERR_put_error(0x14, 0xA8, 0xC4, 0, 0);
        return 0;
    }
    ctx = crypto_malloc(sizeof(Type3));
    if (ctx == 0) {
        goto fail;
    }
    libc_memset(ctx, 0, sizeof(Type3));
    ctx->session_cache_mode = 2;
    ctx->session_cache_size = 0x5000;
    ctx->method = method;
    ctx->cert_store = 0;
    ctx->f28 = 0;
    ctx->f2C = 0;
    ctx->session_timeout = ctx->method->get_default_timeout();
    ctx->f40 = 0;
    ctx->f44 = 0;
    ctx->f48 = 0;
    libc_memset(ctx->f4C, 0, sizeof(ctx->f4C));
    ctx->f7C = 0;
    ctx->f80 = 0;
    ctx->f84 = 0;
    ctx->f88 = 0;
    ctx->f8C = 0;
    ctx->f90 = 0;
    ctx->f94 = 0;
    ctx->f98 = 0;
    ctx->f9C = 0;
    ctx->fA4 = 0;
    ctx->fAC = 0;
    ctx->fB0 = 0;
    ctx->references = 1;
    ctx->fA8 = -1;
    if ((ctx->cert = ssl_cert_new()) == 0) {
        goto fail;
    }
    ctx->fD8 = 0;
    ctx->fDC = 0;
    if ((ctx->sessions = lh_new(D_00528600, D_00528630)) == 0) {
        goto fail;
    }
    if ((ctx->cert_store = ssl_dispatch_store_new()) != 0) {
        if (ssl_get_ex_data_x509_store_ctx_idx() < 0) {
            ERR_put_error(0x14, 0xA8, 0x10D, 0, 0);
            goto fail;
        }
    }
    ssl_create_cipher_list(ctx->method, &ctx->cipher_list, &ctx->sorted_cipher_list, str_all_adh_rc4_rsa_high_medium);
    if (ctx->cipher_list == 0 || *ctx->cipher_list <= 0) {
        ERR_put_error(0x14, 0xA8, 0xA1, 0, 0);
        goto cleanup;
    }
    if ((ctx->ssl2_md5_digest = obj_name_get_digest(str_ssl2_md5_2)) == 0) {
        ERR_put_error(0x14, 0xA8, 0xF1, 0, 0);
        goto cleanup;
    }
    if ((ctx->md5_digest = obj_name_get_digest(str_ssl3_md5_2)) == 0) {
        ERR_put_error(0x14, 0xA8, 0xF2, 0, 0);
        goto cleanup;
    }
    if ((ctx->sha1_digest = obj_name_get_digest(str_ssl3_sha1_2)) == 0) {
        ERR_put_error(0x14, 0xA8, 0xF3, 0, 0);
        goto cleanup;
    }
    if (ssl_test_algorithms(2)) {
        if ((ctx->dsa_sha1_digest = obj_name_get_digest(str_dsa_sha1)) == 0) {
            ERR_put_error(0x14, 0xA8, 0x44E, 0, 0);
            goto cleanup;
        }
    } else {
        ctx->dsa_sha1_digest = 0;
    }
    if ((ctx->client_ca_names = sk_new(0)) == 0) {
        goto fail;
    }
    crypto_new_ex_data(g, ctx, ctx->ex_data);
    ctx->f118 = 0x1000;
    ctx->f114 = 0x4000;
    ctx->f110 = 0;
    return ctx;
fail:
    ERR_put_error(0x14, 0xA8, 0x21, 0, 0);
cleanup:
    if (ctx != 0) {
        SSL_CTX_free(ctx);
    }
    return 0;
}
