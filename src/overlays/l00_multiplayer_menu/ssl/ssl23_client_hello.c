/* cflags: @ee29 @eeas -O2 -G8 -fno-strict-aliasing */
/* C adapted from rac3 func_L39_004BF3A0 (L39); names from relocations vs retail. */
#include "common.h"
#include "names/core.h"
#include "names/levels.h"


typedef struct BufMem {
    s32 pad0;
    u8 *buf;
} BufMem;
typedef struct SslContext {
    u8 pad0[0x80];
    s32 (*cb)(void *, s32, s32, s32);
    s32 arg;
} SslContext;
typedef struct Ssl3State {
    u8 pad0[0x64];
    u8 client_random[32];
} Ssl3State;
typedef struct SslConnection {
    u8 pad0[0x30];
    s32 state;
    u8 pad34[0x3C - 0x34];
    BufMem *c;
    s32 init_num;
    s32 init_off;
    u8 pad48[0x54 - 0x48];
    Ssl3State *s3;
    u8 pad58[0xC4 - 0x58];
    s32 (*cb)(void *, s32, s32, s32);
    s32 arg;
    u8 padCC[0xDC - 0xCC];
    SslContext *ctx;
    u8 padE0[0x100 - 0xE0];
    unsigned long options;
    u8 pad108[0x10C - 0x108];
    s32 client_version;
} SslConnection;
extern s32 crypto_random_get_method(void);
extern s32 crypto_random_bytes(s32, u8 *, s32);
extern s32 ssl_get_ciphers(SslConnection *);
extern s32 ssl_encode_cipher_list(SslConnection *, s32, u8 *);
extern s32 ERR_put_error(s32, s32, s32, s32, s32);
extern void ssl3_update_finished_digests(SslConnection *, u8 *, s32);
extern s32 ssl23_write_bytes(SslConnection *);
extern void libc_memset(void *, s32, s32);
extern void *libc_memcpy(void *, void *, s32);

/* Builds the version-negotiating client hello, offering TLS 1.0, SSLv3 or SSLv2 as the options
   allow, then writes it. Returns the write result or -1. */
s32 ssl23_client_hello(SslConnection *s) {
    s32 (*cb)(void *, s32, s32, s32) = 0;
    s32 arg = 0;
    u8 *buf;
    u8 *p;
    u8 *ciphers_out;
    s32 i;
    s32 challenge_length;

    if (s->cb) {
        cb = s->cb;
        arg = s->arg;
    } else if (s->ctx->cb) {
        cb = s->ctx->cb;
        arg = s->ctx->arg;
    }
    buf = s->c->buf;
    if (s->state == 0x1210) {
        p = s->s3->client_random;
        crypto_random_bytes(crypto_random_get_method(), p, 0x20);
        ciphers_out = buf + 2;
        p = buf + 11;
        *(ciphers_out++) = 1;
        if ((s->options & 0x4000000) == 0) {
            *(ciphers_out++) = 3;
            *(ciphers_out++) = 1;
            s->client_version = 0x301;
        } else if ((s->options & 0x2000000) == 0) {
            *(ciphers_out++) = 3;
            *(ciphers_out++) = 0;
            s->client_version = 0x300;
        } else if ((s->options & 0x1000000) == 0) {
            *(ciphers_out++) = 0;
            *(ciphers_out++) = 2;
            s->client_version = 2;
        } else {
            if (cb) {
                cb(s, 0x4008, 0, arg);
            }
            ERR_put_error(0x14, 0x74, 0xBF, 0, 0);
            return -1;
        }
        i = ssl_encode_cipher_list(s, ssl_get_ciphers(s), p);
        if (i == 0) {
            if (cb) {
                cb(s, 0x4004, 1, arg);
            }
            ERR_put_error(0x14, 0x74, 0xB5, 0, 0);
            return -1;
        }
        ciphers_out[1] = i;
        ciphers_out[0] = i >> 8;
        ciphers_out += 2;
        p += i;
        ciphers_out[0] = 0;
        ciphers_out[1] = 0;
        ciphers_out += 2;
        if (s->options & 2) {
            challenge_length = 16;
        } else {
            challenge_length = 32;
        }
        if (32 < challenge_length) {
            i = 32;
        } else {
            i = challenge_length;
        }
        ciphers_out[1] = i;
        ciphers_out[0] = 0;
        ciphers_out += 2;
        libc_memset(s->s3->client_random, 0, 0x20);
        crypto_random_bytes(crypto_random_get_method(), &s->s3->client_random[32 - i], i);
        libc_memcpy(p, &s->s3->client_random[32 - i], i);
        p += i;
        i = p - (buf + 2);
        buf[1] = i;
        buf[0] = (i >> 8) | 0x80;
        s->state = 0x1211;
        s->init_num = i + 2;
        s->init_off = 0;
        ssl3_update_finished_digests(s, buf + 2, i);
    }
    return ssl23_write_bytes(s);
}
