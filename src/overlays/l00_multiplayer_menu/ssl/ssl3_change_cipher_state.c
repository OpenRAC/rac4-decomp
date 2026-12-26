/* cflags: @ee29 @eeas -O2 -G8 -fno-strict-aliasing */
/* Ported by hdglifezach/openrac-deadlocked 2c4b3138 (decomp/matched) from rac3-decomp's func_L39_004EBB10 (src/levels/39_multiplayer_menu/L39_004EB8B0.c at fbb91ce4), with this game's names and offsets. */
#include "common.h"
#include "names/core.h"
#include "names/levels.h"

extern void *evp_md_ctx_new(void);

extern void *evp_md5(void);

extern s32 evp_digest_init(void *, void *);

extern void evp_digest_update(void *, void *, s32);

extern void evp_digest_final(void *, void *, u32 *);

extern void evp_md_ctx_free(void *);

extern void *libc_memcpy(void *, const void *, u32);

extern void *libc_memset(void *, s32, u32);

/* OpenSSL 0.9.x tls1_change_cipher_state (t1_enc.c) */
typedef struct SslCipherState { s32 mac_size; void *md_ctx; void *cipher_ctx; } SslCipherState;
typedef struct SslCipher { char pad[0x10]; unsigned long algorithms; unsigned long algo_strength; } SslCipher;
typedef struct Ssl3State {
    char pad0[0xC]; u8 read_sequence[8];
    u8 read_mac_secret[0x14];
    u8 write_sequence[8];
    u8 write_mac_secret[0x14];
    u8 server_random[0x20];
    u8 client_random[0x20];
    char pad1[0x15C - 0x84]; SslCipher *new_cipher;
    char pad2[0x184 - 0x160]; s32 key_block_length;
    u8 *key_block;
    void *new_sym_enc;
    void *new_hash;
} Ssl3State;
typedef struct SslSession { s32 f0; s32 key_arg_length; } SslSession;
typedef struct SslConnection {
    char pad0[0x54]; Ssl3State *s3;
    char pad1[0x10]; SslCipherState read; SslCipherState write;
    void *f80;
    char pad3[0x2C]; SslSession *session;
} SslConnection;
extern s32 evp_cipher_ctx_new(void);
extern s32 evp_md_get_size(void *);
extern s32 evp_cipher_ctx_reset(s32);
extern s32 evp_cipher_key_length(void *);
extern s32 evp_cipher_iv_length(void *);
extern s32 ERR_put_error(s32, s32, s32, s32, s32);
extern void evp_cipher_init(s32 *, s32, s32, s32, s32);

/* Sets up the read or write cipher and MAC from the key block for the given direction, deriving
   export-grade keys when the cipher requires it. Returns 1, or 0 on error. */
s32 ssl3_change_cipher_state(SslConnection *ssl, s32 direction) {
    u8 tmp1[32];
    u8 iv1[32];
    u8 *mac_secret;
    s32 cc;
    u8 *p, *ms, *key, *iv, *er1, *er2;
    void *c, *m, *ctx;
    SslCipherState *dd;
    s32 _exp, n, i, j, k;

    c = ssl->s3->new_sym_enc;
    m = ssl->s3->new_hash;
    _exp = (s32)(ssl->s3->new_cipher->algorithms >> 20) & 1;
    if (direction & 1) {
        libc_memset(ssl->s3->read_sequence, 0, 8);
        dd = &ssl->read;
        mac_secret = ssl->s3->read_mac_secret;
    } else {
        libc_memset(ssl->s3->write_sequence, 0, 8);
        dd = &ssl->write;
        mac_secret = ssl->s3->write_mac_secret;
    }
    if (dd->cipher_ctx == 0) {
        if ((dd->cipher_ctx = evp_cipher_ctx_new()) == 0) goto err;
    }
    if (dd->md_ctx == 0) {
        if ((dd->md_ctx = evp_md_ctx_new()) == 0) goto err;
    }
    ssl->f80 = evp_md_ctx_free;
    if (!evp_digest_init(dd->md_ctx, m)) goto err;
    dd->mac_size = evp_md_get_size(m);
    cc = (s32)dd->cipher_ctx;
    if (!evp_cipher_ctx_reset(cc)) goto err;

    p = ssl->s3->key_block;
    i = evp_md_get_size(m);
    if (_exp) {
        j = ssl->s3->new_cipher->algo_strength & 0xFF;
    } else {
        j = evp_cipher_key_length(c);
    }
    k = evp_cipher_iv_length(c);
    if (direction == 0x12 || direction == 0x21) {
        ms = &p[0]; n = i + i;
        key = &p[n]; n += j + j;
        iv = &p[n]; n += k + k;
        er1 = ssl->s3->client_random;
        er2 = ssl->s3->server_random;
    } else {
        n = i;
        ms = &p[n]; n += i + j;
        key = &p[n]; n += j + k;
        iv = &p[n]; n += k;
        er1 = ssl->s3->server_random;
        er2 = ssl->s3->client_random;
    }
    if (n > ssl->s3->key_block_length) {
        ERR_put_error(0x14, 0x81, 0x9D, 0, 0);
        goto err2;
    }
    libc_memcpy(mac_secret, ms, i);
    if (_exp) {
        ctx = evp_md_ctx_new();
        evp_digest_init(ctx, evp_md5());
        evp_digest_update(ctx, key, j);
        evp_digest_update(ctx, er1, 32);
        evp_digest_update(ctx, er2, 32);
        evp_digest_final(ctx, tmp1, 0);
        key = tmp1;
        if (k > 0) {
            evp_digest_init(ctx, 0);
            evp_digest_update(ctx, er1, 32);
            evp_digest_update(ctx, er2, 32);
            evp_digest_final(ctx, iv1, 0);
            iv = iv1;
        }
        evp_md_ctx_free(ctx);
    }
    ssl->session->key_arg_length = 0;
    if (!((s32 (*)(s32 *, s32, s32, s32, s32))evp_cipher_init)((s32 *)cc, (s32)c, (s32)key, (s32)iv, direction & 2)) goto err2;
    libc_memset(tmp1, 0, 32);
    libc_memset(iv1, 0, 32);
    return 1;
err:
    ERR_put_error(0x14, 0x81, 0x21, 0, 0);
err2:
    return 0;
}
