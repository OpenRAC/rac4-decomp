/* cflags: @ee29 -O2 -G8 -fno-strict-aliasing */
#include "common.h"
#include "names/core.h"
#include "names/levels.h"

/* Adapted from OpenRAC/rac3-decomp 5ba01ef347dc45bc973e5e06170416cf52729c35,
 * src/levels/39_multiplayer_menu/Type1.c (func_L39_004C09B0). */
typedef struct Type2 {
    s32 pad0;
    u8 *buf;
} Type2;
typedef struct Type3 {
    s32 f0;
} Type3;
typedef struct Type4 {
    s32 pad0;
    Type3 *f4;
} Type4;
typedef struct Type5 {
    u8 pad0[0x44];
    s32 session_id_length;
    u8 pad48[0x90 - 0x48];
    Type4 *f90;
    s32 f94;
    u8 pad98[0xAC - 0x98];
    s32 cipher;
    u8 padB0[0xB8 - 0xB0];
    s32 ciphers;
} Type5;
typedef struct Type6 {
    u8 pad0[0x90];
    s32 connection_id_length;
    u8 conn_id[0xE8 - 0x94];
    s32 fE8;
    s32 fEC;
    s32 fF0;
    s32 fF4;
} Type6;
typedef struct SslContext {
    u8 pad0[0x80];
    s32 (*cb)(void *, s32, s32, s32);
    s32 arg;
} SslContext;
typedef struct Type7 {
    s32 version;
    u8 pad4[0x30 - 4];
    s32 state;
    u8 pad34[0x3C - 0x34];
    Type2 *init_buf;
    s32 init_num;
    s32 init_off;
    u8 pad48[0x50 - 0x48];
    Type6 *s2;
    u8 pad54[0x5C - 0x54];
    s32 hit;
    u8 pad60[0xB0 - 0x60];
    Type5 *sess;
    u8 padB4[0xC4 - 0xB4];
    s32 (*cb)(void *, s32, s32, s32);
    s32 arg;
    u8 padCC[0xDC - 0xCC];
    SslContext *ctx;
    u8 padE0[0x100 - 0xE0];
    unsigned long flags;
} Type7;
typedef struct SslMethod {
    u8 pad0[0x3C];
    s32 (*put_cipher_by_char)(void *cipher, u8 *p);
} SslMethod;
typedef struct Type9 {
    s32 length;
    u8 *data;
} Type9;
typedef struct Ssl2State {
    u8 pad0[0xC];
    s32 ssl2_rollback;
} Ssl2State;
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
    void *session_cert;
    u8 pad94[0xAC - 0x94];
    SslCipher *cipher;
} SslSession;
typedef struct SslConnection {
    u8 pad0[8];
    SslMethod *method;
    u8 pad0C[0x30 - 0xC];
    s32 state;
    u8 pad34[0x3C - 0x34];
    Type9 *init_buf;
    s32 init_num;
    s32 init_off;
    u8 pad48[0x50 - 0x48];
    Ssl2State *s2;
    u8 pad54[0xB0 - 0x54];
    SslSession *session;
    u8 padB4[0x100 - 0xB4];
    long options;
} SslConnection;

/* OpenSSL SSLv2 client_hello (s2_clnt.c), with an info-callback on the error path */
typedef struct SslHello SslHello;
typedef void (*Type15)(SslHello *, s32, s32, s32);

typedef struct {
    s32 ssl_version;
    u8 pad4[0x40];
    u32 session_id_length;
    u8 session_id[0x20];
    u8 pad68[0x24];
    s32 not_resumable;
} Type16;

typedef struct {
    u8 pad0[0x6C];
    s32 challenge_length;
    u8 challenge[0x10];
} Type17;

typedef struct {
    s32 length;
    u8 *data;
} BufMem;

typedef struct {
    u8 pad0[0x80];
    Type15 info_callback;
    s32 info_arg;
} Type19;

struct SslHello {
    s32 version;
    u8 pad4[0x2C];
    s32 state;
    u8 pad34[0x8];
    BufMem *init_buf;
    s32 init_num;
    s32 init_off;
    u8 pad48[0x8];
    Type17 *s2;
    u8 pad54[0x5C];
    Type16 *session;
    u8 padB4[0x10];
    Type15 info_callback;
    s32 info_arg;
    u8 padCC[0x10];
    Type19 *ctx;
};

extern void *libc_memcpy(void *, void *, s32);
extern void *memcpy(void *, const void *, unsigned int);
extern void *ssl_get_ciphers(SslHello *);
extern s32 ssl_encode_cipher_list(SslHello *, void *, u8 *);
extern void *crypto_random_get_method(void);
extern s32 crypto_random_bytes(void *, void *, s32);
extern s32 ssl2_do_write(struct SslConnection *);

/* Builds the SSLv2 client hello with cipher list, session id and random challenge, then writes
   it. Returns the write result or -1. */
s32 ssl2_client_hello(SslHello *ssl) {
    u8 *buf;
    u8 *p;
    u8 *body;
    s32 i;
    s32 cipher_bytes;
    Type15 info_callback = 0;
    s32 info_arg = 0;

    buf = ssl->init_buf->data;
    if (ssl->state == 0x1010) {
        if (ssl->session == 0 || ssl->session->ssl_version != ssl->version ||
            ssl->session->not_resumable) {
            if (!ssl_get_new_session((Type7 *)ssl, 0)) {
                ssl2_send_error((struct SslConnection *)ssl, 0);
                return -1;
            }
        }

        p = buf;
        body = p + 9;
        *(p++) = 1;
        (p[0] = (u8)((2 >> 8) & 0xff), p[1] = (u8)(2 & 0xff)), p += 2;

        cipher_bytes = ssl_encode_cipher_list(ssl, ssl_get_ciphers(ssl), body);
        body += cipher_bytes;

        if (cipher_bytes == 0) {
            if (ssl->info_callback != 0) {
                info_callback = ssl->info_callback;
                info_arg = ssl->info_arg;
            } else if (ssl->ctx->info_callback != 0) {
                info_callback = ssl->ctx->info_callback;
                info_arg = ssl->ctx->info_arg;
            }
            if (info_callback != 0) {
                info_callback(ssl, 0x4008, 1, info_arg);
            }
            ERR_put_error(0x14, 0x65, 0xB5, 0, 0);
            return -1;
        }

        (p[0] = (u8)((cipher_bytes >> 8) & 0xff), p[1] = (u8)(cipher_bytes & 0xff)), p += 2;

        if (ssl->session->session_id_length > 0 && ssl->session->session_id_length <= 0x20) {
            i = ssl->session->session_id_length;
            (p[0] = (u8)((i >> 8) & 0xff), p[1] = (u8)(i & 0xff)), p += 2;
            libc_memcpy(body, ssl->session->session_id, i);
            body += i;
        } else {
            (p[0] = (u8)((0 >> 8) & 0xff), p[1] = (u8)(0 & 0xff)), p += 2;
        }

        ssl->s2->challenge_length = 0x10;
        (p[0] = (u8)((0x10 >> 8) & 0xff), p[1] = (u8)(0x10 & 0xff)), p += 2;
        crypto_random_bytes(crypto_random_get_method(), ssl->s2->challenge, 0x10);
        memcpy(body, ssl->s2->challenge, 0x10);
        body += 0x10;

        ssl->state = 0x1011;
        ssl->init_num = body - buf;
        ssl->init_off = 0;
    }
    return ssl2_do_write((struct SslConnection *)ssl);
}
