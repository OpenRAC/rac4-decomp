/* cflags: @ee29 @eeas -O2 -G8 -fno-strict-aliasing */
/* Ported by hdglifezach/openrac-deadlocked 2c4b3138 (decomp/matched) from rac3-decomp's func_L39_004EBB10 (src/levels/39_multiplayer_menu/L39_004EB8B0.c at fbb91ce4), with this game's names and offsets. */
#include "common.h"
#include "names/core.h"
#include "names/levels.h"

extern void *evp_md_ctx_new(void);

extern void *func_L00_0051B498(void);

extern s32 func_L00_00519490(void *, void *);

extern void evp_digest_update(void *, void *, s32);

extern void evp_digest_final(void *, void *, u32 *);

extern void func_L00_0051A7B8(void *);

extern void *libc_memcpy(void *, const void *, u32);

extern void *libc_memset(void *, s32, u32);

/* OpenSSL 0.9.x tls1_change_cipher_state (t1_enc.c) */
typedef struct X_004EBB10 { s32 mac_size; void *md_ctx; void *cipher_ctx; } X_004EBB10;
typedef struct C_004EBB10 { char pad[0x10]; unsigned long algorithms; unsigned long algo_strength; } C_004EBB10;
typedef struct S3_004EBB10 {
    char pad0[0xC]; u8 read_sequence[8];
    u8 read_mac_secret[0x14];
    u8 write_sequence[8];
    u8 write_mac_secret[0x14];
    u8 server_random[0x20];
    u8 client_random[0x20];
    char pad1[0x15C - 0x84]; C_004EBB10 *new_cipher;
    char pad2[0x184 - 0x160]; s32 key_block_length;
    u8 *key_block;
    void *new_sym_enc;
    void *new_hash;
} S3_004EBB10;
typedef struct Sess_004EBB10 { s32 f0; s32 key_arg_length; } Sess_004EBB10;
typedef struct S_004EBB10 {
    char pad0[0x54]; S3_004EBB10 *s3;
    char pad1[0x10]; X_004EBB10 read; X_004EBB10 write;
    void *f80;
    char pad3[0x2C]; Sess_004EBB10 *session;
} S_004EBB10;
extern s32 evp_cipher_ctx_new(void);
extern s32 func_L00_0051A6E0(void *);
extern s32 func_L00_0051A258(s32);
extern s32 func_L00_0051A6F8(void *);
extern s32 func_L00_0051A700(void *);
extern s32 ERR_put_error(s32, s32, s32, s32, s32);
extern void evp_cipher_init(s32 *, s32, s32, s32, s32);

/* Sets up the read or write cipher and MAC from the key block for the given direction, deriving
   export-grade keys when the cipher requires it. Returns 1, or 0 on error. */
s32 func_L00_00527910(S_004EBB10 *ssl, s32 direction) {
    u8 tmp1[32];
    u8 iv1[32];
    u8 *mac_secret;
    s32 cc;
    u8 *p, *ms, *key, *iv, *er1, *er2;
    void *c, *m, *ctx;
    X_004EBB10 *dd;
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
    ssl->f80 = func_L00_0051A7B8;
    if (!func_L00_00519490(dd->md_ctx, m)) goto err;
    dd->mac_size = func_L00_0051A6E0(m);
    cc = (s32)dd->cipher_ctx;
    if (!func_L00_0051A258(cc)) goto err;

    p = ssl->s3->key_block;
    i = func_L00_0051A6E0(m);
    if (_exp) {
        j = ssl->s3->new_cipher->algo_strength & 0xFF;
    } else {
        j = func_L00_0051A6F8(c);
    }
    k = func_L00_0051A700(c);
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
        func_L00_00519490(ctx, func_L00_0051B498());
        evp_digest_update(ctx, key, j);
        evp_digest_update(ctx, er1, 32);
        evp_digest_update(ctx, er2, 32);
        evp_digest_final(ctx, tmp1, 0);
        key = tmp1;
        if (k > 0) {
            func_L00_00519490(ctx, 0);
            evp_digest_update(ctx, er1, 32);
            evp_digest_update(ctx, er2, 32);
            evp_digest_final(ctx, iv1, 0);
            iv = iv1;
        }
        func_L00_0051A7B8(ctx);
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
