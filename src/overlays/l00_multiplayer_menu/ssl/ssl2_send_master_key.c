/* cflags: @ee29 -O2 -G8 -fno-strict-aliasing */
#include "common.h"
#include "names/core.h"
#include "names/levels.h"

/* Adapted from OpenRAC/rac3-decomp 5ba01ef347dc45bc973e5e06170416cf52729c35,
 * src/levels/39_multiplayer_menu/Type1.c (func_L39_004C0BD8). */
typedef struct SslMethod {
    u8 pad0[0x3C];
    s32 (*put_cipher_by_char)(void *cipher, u8 *p);
} SslMethod;

typedef struct Type3 {
    s32 length;
    u8 *data;
} Type3;

typedef struct Type4 {
    u8 pad0[0xC];
    s32 ssl2_rollback;
} Type4;

typedef struct SslCipher {
    u8 pad0[0x18];
    unsigned long f18;
} SslCipher;

typedef struct SslSession {
    u8 pad0[4];
    s32 key_arg_length;
    u8 key_arg[8];
    s32 master_key_length;
    u8 master_key[0x7C];
    void *f90;
    u8 pad94[0xAC - 0x94];
    SslCipher *cipher;
} SslSession;

typedef struct SslConnection {
    u8 pad0[8];
    SslMethod *method;
    u8 pad0C[0x30 - 0xC];
    s32 state;
    u8 pad34[0x3C - 0x34];
    Type3 *init_buf;
    s32 init_num;
    s32 init_off;
    u8 pad48[0x50 - 0x48];
    Type4 *s2;
    u8 pad54[0xB0 - 0x54];
    SslSession *session;
    u8 padB4[0x100 - 0xB4];
    long options;
} SslConnection;

extern void *crypto_random_get_method(void);
extern s32 ssl_cipher_get_evp(void *, void **, void **);
extern void ssl2_send_error(SslConnection *, s32);
extern s32 ERR_put_error(s32, s32, s32, s32, s32);
extern s32 evp_cipher_iv_length(void *);
extern s32 evp_cipher_key_length(void *);
extern s32 crypto_random_bytes(void *, void *, s32);
extern void *libc_memcpy(void *, void *, s32);
extern s32 ssl2_encrypt_key(void *, s32, void *, void *, s32);
extern s32 ssl2_do_write(SslConnection *);

/* Sends the SSLv2 client master key message: picks key lengths for the cipher, creates random
   key material and encrypts the secret part with the server key. Returns the write result or -1. */
s32 ssl2_send_master_key(SslConnection *ssl) {
    void *rng = crypto_random_get_method();
    u8 *buf = ssl->init_buf->data;
    u8 *p;
    u8 *body;
    SslSession *sess;
    void *c;
    void *md;
    s32 i;
    s32 clear_length;
    s32 encrypted_length;
    s32 key_arg_length;

    p = buf;
    if (ssl->state == 0x1030) {
        if (!ssl_cipher_get_evp(ssl->session->cipher, &c, &md)) {
            ssl2_send_error(ssl, 1);
            ERR_put_error(0x14, 0x66, 0xCE, 0, 0);
            return -1;
        }
        sess = ssl->session;
        *(p++) = 2;
        body = p + 9;
        i = ssl->method->put_cipher_by_char(sess->cipher, p);
        p += i;

        i = evp_cipher_iv_length(c);
        sess->key_arg_length = i;
        if (i > 0) {
            crypto_random_bytes(rng, sess->key_arg, i);
        }

        i = evp_cipher_key_length(c);
        sess->master_key_length = i;
        if (i > 0) {
            crypto_random_bytes(rng, sess->master_key, i);
        }

        encrypted_length = sess->cipher->f18 & 0xFF;
        if (encrypted_length == 0) {
            encrypted_length = i;
        }
        if (i < encrypted_length) {
            ssl2_send_error(ssl, 0);
            ERR_put_error(0x14, 0x66, 0x8B, 0, 0);
            return -1;
        }
        clear_length = i - encrypted_length;
        p[1] = clear_length;
        p[0] = clear_length >> 8;
        p += 2;
        libc_memcpy(body, sess->master_key, clear_length);
        body += clear_length;

        encrypted_length = ssl2_encrypt_key(sess->f90, encrypted_length, &sess->master_key[clear_length], body, ssl->s2->ssl2_rollback ? 2 : 1);
        if (encrypted_length <= 0) {
            ssl2_send_error(ssl, 0);
            ERR_put_error(0x14, 0x66, 0xD0, 0, 0);
            return -1;
        }
        if (ssl->options & 0x8000000) {
            body[1]++;
        }
        if (ssl->options & 0x10000000) {
            sess->master_key[clear_length]++;
        }
        p[1] = encrypted_length;
        p[0] = encrypted_length >> 8;
        p += 2;
        body += encrypted_length;
        key_arg_length = sess->key_arg_length;
        p[1] = key_arg_length;
        p[0] = key_arg_length >> 8;
        p += 2;
        libc_memcpy(body, sess->key_arg, key_arg_length);
        body += key_arg_length;

        ssl->state = 0x1031;
        ssl->init_num = body - buf;
        ssl->init_off = 0;
    }
    return ssl2_do_write(ssl);
}
