/* cflags: @ee29 @eeas -O2 -G8 -fno-strict-aliasing */
/* C adapted from rac3 func_L39_004BF3A0 (L39); names from relocations vs retail. */
#include "common.h"
#include "names/core.h"
#include "names/levels.h"


typedef struct C_004BF3A0 {
    s32 pad0;
    u8 *buf;
} C_004BF3A0;
typedef struct D_004BF3A0 {
    u8 pad0[0x80];
    s32 (*cb)(void *, s32, s32, s32);
    s32 arg;
} D_004BF3A0;
typedef struct R_004BF3A0 {
    u8 pad0[0x64];
    u8 client_random[32];
} R_004BF3A0;
typedef struct S_004BF3A0 {
    u8 pad0[0x30];
    s32 state;
    u8 pad34[0x3C - 0x34];
    C_004BF3A0 *c;
    s32 init_num;
    s32 init_off;
    u8 pad48[0x54 - 0x48];
    R_004BF3A0 *f54;
    u8 pad58[0xC4 - 0x58];
    s32 (*cb)(void *, s32, s32, s32);
    s32 arg;
    u8 padCC[0xDC - 0xCC];
    D_004BF3A0 *fDC;
    u8 padE0[0x100 - 0xE0];
    unsigned long options;
    u8 pad108[0x10C - 0x108];
    s32 client_version;
} S_004BF3A0;
extern s32 func_L00_00520E90(void);
extern s32 func_L00_00520DC8(s32, u8 *, s32);
extern s32 ssl_get_ciphers(S_004BF3A0 *);
extern s32 ssl_encode_cipher_list(S_004BF3A0 *, s32, u8 *);
extern s32 ERR_put_error(s32, s32, s32, s32, s32);
extern void func_L00_004FE1F8(S_004BF3A0 *, u8 *, s32);
extern s32 func_L00_004FBC20(S_004BF3A0 *);
extern void libc_memset(void *, s32, s32);
extern void *libc_memcpy(void *, void *, s32);

/* Builds the version-negotiating client hello, offering TLS 1.0, SSLv3 or SSLv2 as the options
   allow, then writes it. Returns the write result or -1. */
s32 ssl23_client_hello(S_004BF3A0 *s) {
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
    } else if (s->fDC->cb) {
        cb = s->fDC->cb;
        arg = s->fDC->arg;
    }
    buf = s->c->buf;
    if (s->state == 0x1210) {
        p = s->f54->client_random;
        func_L00_00520DC8(func_L00_00520E90(), p, 0x20);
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
        libc_memset(s->f54->client_random, 0, 0x20);
        func_L00_00520DC8(func_L00_00520E90(), &s->f54->client_random[32 - i], i);
        libc_memcpy(p, &s->f54->client_random[32 - i], i);
        p += i;
        i = p - (buf + 2);
        buf[1] = i;
        buf[0] = (i >> 8) | 0x80;
        s->state = 0x1211;
        s->init_num = i + 2;
        s->init_off = 0;
        func_L00_004FE1F8(s, buf + 2, i);
    }
    return func_L00_004FBC20(s);
}
