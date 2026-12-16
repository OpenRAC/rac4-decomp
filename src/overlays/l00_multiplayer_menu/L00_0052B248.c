/* cflags: @ee29 @eeas -O2 -G8 -fno-strict-aliasing */
/* C adapted from rac3 func_L39_004EF448 (L39); names from relocations vs retail. */
#include "common.h"






extern s32 func_L00_004F84C8(s32, s32, s32, s32, s32);

extern s32 func_L00_0051A6E0(s32);

extern void *func_L00_0051AE10(void);

extern void func_L00_0051AEE0(void *);

extern s32 func_L00_0051B060(void *, u8 *, s32, s32);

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
extern void *func_0011A370(void *, const void *, u32);
extern void *func_0011A518(void *, s32, u32);
extern char D_004AF970[];
extern char D_004AF988[];
extern char D_004AF9A0[];
extern char D_004AF9B0[];
extern void *func_L00_0051A350(void);
extern s32 func_L00_0051A258(void *);
extern s32 func_L00_0051A6F8(void *);
extern s32 func_L00_0051A700(void *);
extern s32 func_L00_00540960(void *, void *, u8 *, u8 *, s32);

s32 func_L00_0052B248(SSL_004EF448 *s, s32 which) {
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

    if (which & 1) {
        d = &s->rd;
        func_0011A518(s->s3->read_sequence, 0, 8);
        mac_secret = s->s3->read_mac_secret;
    } else {
        d = &s->wr;
        func_0011A518(s->s3->write_sequence, 0, 8);
        mac_secret = s->s3->write_mac_secret;
    }

    if (d->cipher == 0 && (d->cipher = func_L00_0051A350()) == 0) {
        goto err;
    }
    if (d->hmac == 0 && (d->hmac = func_L00_0051AE10()) == 0) {
        goto err;
    }
    s->hmac_free = func_L00_0051AEE0;
    if (!func_L00_0051B060(d->hmac, 0, 0, (s32)m)) {
        goto err;
    }
    d->mac_size = func_L00_0051A6E0((s32)m);
    dd = d->cipher;
    if (!func_L00_0051A258(dd)) {
        goto err;
    }

    p = s->s3->key_block;
    i = func_L00_0051A6E0((s32)m);
    j = (s32)(s->s3->new_cipher->algo_strength & 0xFF);
    if (j == 0) {
        j = func_L00_0051A6F8(c);
    }
    k = func_L00_0051A700(c);
    if (which == 0x12 || which == 0x21) {
        ms = &p[0];
        n = i + i;
        key = &p[n];
        n += j + j;
        iv = &p[n];
        n += k + k;
        exp_label = (u8 *)D_004AF970;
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
        exp_label = (u8 *)D_004AF988;
        exp_label_len = 16;
        client_write = 0;
    }

    if (n > s->s3->key_block_length) {
        func_L00_004F84C8(20, 0xD2, 0x9D, 0, 0);
        goto err2;
    }

    func_0011A370(mac_secret, ms, i);
    if (_exp) {
        p = buf;
        func_0011A370(p, exp_label, exp_label_len);
        p += exp_label_len;
        __builtin_memcpy(p, s->s3->client_random, 32);
        p += 32;
        __builtin_memcpy(p, s->s3->server_random, 32);
        p += 32;
        if (!func_L00_0052B040(s->ctx->md5, s->ctx->sha1, (s32)buf, p - buf, key, j,
                               tmp1, tmp2, func_L00_0051A6F8(c))) {
            return 0;
        }
        key = tmp1;

        if (k > 0) {
            p = buf;
            __builtin_memcpy(p, D_004AF9A0, 8);
            p += 8;
            __builtin_memcpy(p, s->s3->client_random, 32);
            p += 32;
            __builtin_memcpy(p, s->s3->server_random, 32);
            p += 32;
            if (!func_L00_0052B040(s->ctx->md5, s->ctx->sha1, (s32)buf, p - buf,
                                   (u8 *)D_004AF9B0, 0, iv1, iv2, k * 2)) {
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

    if (!func_L00_00540960(dd, c, key, iv, which & 2)) {
        return 0;
    }
    func_0011A518(tmp1, 0, sizeof(tmp1));
    func_0011A518(tmp2, 0, sizeof(tmp2));
    func_0011A518(iv1, 0, sizeof(iv1));
    func_0011A518(iv2, 0, sizeof(iv2));
    return 1;
err:
    func_L00_004F84C8(20, 0xD2, 0x21, 0, 0);
err2:
    return 0;
}
