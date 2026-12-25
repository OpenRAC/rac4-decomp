/* cflags: @ee29 -O2 -G8 -fno-strict-aliasing */
#include "common.h"
#include "names/core.h"
#include "names/levels.h"

/* Adapted from OpenRAC/rac3-decomp 5ba01ef347dc45bc973e5e06170416cf52729c35,
 * src/levels/39_multiplayer_menu/Type1.c (func_L39_004C0BD8). */
typedef struct Type2 {
    u8 pad0[0x3C];
    s32 (*put_cipher_by_char)(void *cipher, u8 *p);
} Type2;

typedef struct Type3 {
    s32 length;
    u8 *data;
} Type3;

typedef struct Type4 {
    u8 pad0[0xC];
    s32 ssl2_rollback;
} Type4;

typedef struct Type5 {
    u8 pad0[0x18];
    unsigned long f18;
} Type5;

typedef struct Type6 {
    u8 pad0[4];
    s32 key_arg_length;
    u8 key_arg[8];
    s32 master_key_length;
    u8 master_key[0x7C];
    void *f90;
    u8 pad94[0xAC - 0x94];
    Type5 *cipher;
} Type6;

typedef struct Type7 {
    u8 pad0[8];
    Type2 *method;
    u8 pad0C[0x30 - 0xC];
    s32 state;
    u8 pad34[0x3C - 0x34];
    Type3 *init_buf;
    s32 init_num;
    s32 init_off;
    u8 pad48[0x50 - 0x48];
    Type4 *s2;
    u8 pad54[0xB0 - 0x54];
    Type6 *session;
    u8 padB4[0x100 - 0xB4];
    long options;
} Type7;

extern void *func_L00_00520E90(void);
extern s32 func_L00_005061D0(void *, void **, void **);
extern void ssl2_send_error(Type7 *, s32);
extern s32 ERR_put_error(s32, s32, s32, s32, s32);
extern s32 func_L00_0051A700(void *);
extern s32 func_L00_0051A6F8(void *);
extern s32 func_L00_00520DC8(void *, void *, s32);
extern void *libc_memcpy(void *, void *, s32);
extern s32 ssl2_encrypt_key(void *, s32, void *, void *, s32);
extern s32 ssl2_do_write(Type7 *);

/* Sends the SSLv2 client master key message: picks key lengths for the cipher, creates random
   key material and encrypts the secret part with the server key. Returns the write result or -1. */
s32 ssl2_send_master_key(Type7 *ssl) {
    void *rng = func_L00_00520E90();
    u8 *buf = ssl->init_buf->data;
    u8 *p;
    u8 *body;
    Type6 *sess;
    void *c;
    void *md;
    s32 i;
    s32 clear_length;
    s32 encrypted_length;
    s32 key_arg_length;

    p = buf;
    if (ssl->state == 0x1030) {
        if (!func_L00_005061D0(ssl->session->cipher, &c, &md)) {
            ssl2_send_error(ssl, 1);
            ERR_put_error(0x14, 0x66, 0xCE, 0, 0);
            return -1;
        }
        sess = ssl->session;
        *(p++) = 2;
        body = p + 9;
        i = ssl->method->put_cipher_by_char(sess->cipher, p);
        p += i;

        i = func_L00_0051A700(c);
        sess->key_arg_length = i;
        if (i > 0) {
            func_L00_00520DC8(rng, sess->key_arg, i);
        }

        i = func_L00_0051A6F8(c);
        sess->master_key_length = i;
        if (i > 0) {
            func_L00_00520DC8(rng, sess->master_key, i);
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
