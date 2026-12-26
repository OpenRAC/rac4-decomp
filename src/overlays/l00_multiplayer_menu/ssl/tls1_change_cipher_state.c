/* cflags: @ee29 @eeas -O2 -G8 -fno-strict-aliasing */
/* C adapted from rac3 func_L39_004EF448 (L39); names from relocations vs retail. */
#include "common.h"
#include "names/core.h"
#include "names/level_00.h"
#include "names/levels.h"






extern s32 ERR_put_error(s32, s32, s32, s32, s32);

extern s32 evp_md_get_size(s32);

extern void *hmac_ctx_new(void);

extern void hmac_ctx_free(void *);

extern s32 hmac_init(void *, u8 *, s32, s32);

/* OpenSSL tls1_change_cipher_state (t1_enc.c), DNAS variant with an HMAC context per direction */
typedef struct {
    u8 pad0[0x10];
    unsigned long algorithms;
    unsigned long algo_strength;
} CIPH_004EF448;

typedef struct {
    u8 pad0[0xC];
    u8 read_sequence[8];
    u8 read_mac_secret[0x14];
    u8 write_sequence[8];
    u8 write_mac_secret[0x14];
    u8 server_random[0x20];
    u8 client_random[0x20];
    u8 pad84[0x15C - 0x84];
    CIPH_004EF448 *new_cipher;
    u8 pad160[0x184 - 0x160];
    s32 key_block_length;
    u8 *key_block;
    void *new_sym_enc;
    void *new_hash;
} S3_004EF448;

typedef struct {
    s32 mac_size;
    void *hmac;
    void *cipher;
} DIR_004EF448;

typedef struct {
    u8 pad0[4];
    s32 key_arg_length;
} SESS_004EF448;

typedef struct {
    u8 pad0[0x104];
    s32 md5;
    s32 sha1;
} CTX_004EF448;

typedef struct {
    u8 pad0[0x54];
    S3_004EF448 *s3;
    u8 pad58[0x68 - 0x58];
    DIR_004EF448 rd;
    DIR_004EF448 wr;
    void (*hmac_free)(void *);
    u8 pad84[0xB0 - 0x84];
    SESS_004EF448 *session;
    u8 padB4[0xDC - 0xB4];
    CTX_004EF448 *ctx;
} SSL_004EF448;

/* memcpy and memset under their real return type (the file declares them void) */
extern void *libc_memcpy(void *, const void *, u32);
extern void *libc_memset(void *, s32, u32);
extern char tls_label_client_write_key[];
extern char tls_label_server_write_key[];
extern char tls_label_iv_block[];
extern char tls1_export_iv_empty_secret[];
extern void *evp_cipher_ctx_new(void);
extern s32 evp_cipher_ctx_reset(void *);
extern s32 evp_cipher_key_length(void *);
extern s32 evp_cipher_iv_length(void *);
extern s32 evp_cipher_init(void *, void *, u8 *, u8 *, s32);

/* Sets up the MAC and cipher of one direction from the key block after a cipher change, deriving
   shorter keys and IVs for export suites. Returns 1 on success. */
s32 tls1_change_cipher_state(SSL_004EF448 *s, s32 direction) {
    u8 *p, *key_block, *mac_secret;
    u8 *exp_label;
    u8 buf[20 + 32 * 2];
    u8 tmp1[0x20];
    u8 tmp2[0x20];
    u8 iv1[0x40];
    u8 iv2[0x40];
    u8 *ms, *key, *iv;
    s32 client_write;
    DIR_004EF448 *d;
    void *dd;
    void *c;
    void *m;
    s32 _exp, n, i, j, k, exp_label_len;

    _exp = (s->s3->new_cipher->algorithms & 0x100000) != 0;
    c = s->s3->new_sym_enc;
    m = s->s3->new_hash;

    if (direction & 1) {
        d = &s->rd;
        libc_memset(s->s3->read_sequence, 0, 8);
        mac_secret = s->s3->read_mac_secret;
    } else {
        d = &s->wr;
        libc_memset(s->s3->write_sequence, 0, 8);
        mac_secret = s->s3->write_mac_secret;
    }

    if (d->cipher == 0 && (d->cipher = evp_cipher_ctx_new()) == 0) {
        goto err;
    }
    if (d->hmac == 0 && (d->hmac = hmac_ctx_new()) == 0) {
        goto err;
    }
    s->hmac_free = hmac_ctx_free;
    if (!hmac_init(d->hmac, 0, 0, (s32)m)) {
        goto err;
    }
    d->mac_size = evp_md_get_size((s32)m);
    dd = d->cipher;
    if (!evp_cipher_ctx_reset(dd)) {
        goto err;
    }

    p = s->s3->key_block;
    i = evp_md_get_size((s32)m);
    j = (s32)(s->s3->new_cipher->algo_strength & 0xFF);
    if (j == 0) {
        j = evp_cipher_key_length(c);
    }
    k = evp_cipher_iv_length(c);
    if (direction == 0x12 || direction == 0x21) {
        ms = &p[0];
        n = i + i;
        key = &p[n];
        n += j + j;
        iv = &p[n];
        n += k + k;
        exp_label = (u8 *)tls_label_client_write_key;
        exp_label_len = 16;
        client_write = 1;
    } else {
        n = i;
        ms = &p[n];
        n += i + j;
        key = &p[n];
        n += j + k;
        iv = &p[n];
        n += k;
        exp_label = (u8 *)tls_label_server_write_key;
        exp_label_len = 16;
        client_write = 0;
    }

    if (n > s->s3->key_block_length) {
        ERR_put_error(20, 0xD2, 0x9D, 0, 0);
        goto err2;
    }

    libc_memcpy(mac_secret, ms, i);
    if (_exp) {
        p = buf;
        libc_memcpy(p, exp_label, exp_label_len);
        p += exp_label_len;
        __builtin_memcpy(p, s->s3->client_random, 32);
        p += 32;
        __builtin_memcpy(p, s->s3->server_random, 32);
        p += 32;
        if (!tls1_prf(s->ctx->md5, s->ctx->sha1, (s32)buf, p - buf, key, j,
                               tmp1, tmp2, evp_cipher_key_length(c))) {
            return 0;
        }
        key = tmp1;

        if (k > 0) {
            p = buf;
            __builtin_memcpy(p, tls_label_iv_block, 8);
            p += 8;
            __builtin_memcpy(p, s->s3->client_random, 32);
            p += 32;
            __builtin_memcpy(p, s->s3->server_random, 32);
            p += 32;
            if (!tls1_prf(s->ctx->md5, s->ctx->sha1, (s32)buf, p - buf,
                                   (u8 *)tls1_export_iv_empty_secret, 0, iv1, iv2, k * 2)) {
                return 0;
            }
            if (client_write) {
                iv = iv1;
            } else {
                iv = &iv1[k];
            }
        }
    }

    s->session->key_arg_length = 0;

    if (!evp_cipher_init(dd, c, key, iv, direction & 2)) {
        return 0;
    }
    libc_memset(tmp1, 0, sizeof(tmp1));
    libc_memset(tmp2, 0, sizeof(tmp2));
    libc_memset(iv1, 0, sizeof(iv1));
    libc_memset(iv2, 0, sizeof(iv2));
    return 1;
err:
    ERR_put_error(20, 0xD2, 0x21, 0, 0);
err2:
    return 0;
}
