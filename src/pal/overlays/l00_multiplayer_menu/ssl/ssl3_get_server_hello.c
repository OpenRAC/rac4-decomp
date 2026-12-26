/* cflags: @ee29 -O2 -G0 -fno-strict-aliasing */
#include "common.h"
#include "names/pal/core.h"
#include "names/pal/levels.h"

typedef struct SslSession {
    u8 pad0[0x44];
    s32 f44;
    u8 f48[0xAC - 0x48];
    void *fAC;
} SslSession;

typedef struct Type5 {
    u8 pad0[0x44];
    u8 f44[0x20];
    u8 pad64[0x15C - 0x64];
    void *f15C;
} Type5;

typedef struct Type6 {
    u8 pad0[0x4];
    u8 *f4;
} Type6;

typedef struct SslMethod {
    u8 pad0[0x38];
    void *(*f38)(u8 *);
    s32 (*f3C)(void *, void *);
} SslMethod;

typedef struct Type1 {
    s32 f0;
    u8 pad4[0x8 - 0x4];
    SslMethod *f8;
    u8 padC[0x3C - 0xC];
    Type6 *f3C;
    u8 pad40[0x54 - 0x40];
    Type5 *f54;
    u8 pad58[0x5C - 0x58];
    s32 f5C;
    u8 pad60[0xB0 - 0x60];
    SslSession *fB0;
    u8 padB4[0x100 - 0xB4];
    unsigned long f100;
} Type1;

extern s64 func_L00_00527340(Type1 *, s32, s32, s32, u64, s32 *);
extern s32 ssl3_send_alert(Type1 *, s32, s32);
extern void ERR_put_error(s32, s32, s32, s32, s32);
extern s32 libc_memcmp(const void *, const void *, u32);
extern void *libc_memcpy(void *, const void *, u32);
extern s32 ssl_get_new_session(Type1 *, s32);
extern s32 ssl_get_sorted_ciphers(Type1 *);
extern s32 sk_find(void *, s32);

/* OpenSSL ssl3_get_server_hello (s3_clnt.c): checks the version, stores the server random,
 * keeps or replaces the session id, then checks the cipher and compression bytes. */
s32 ssl3_get_server_hello(Type1 *arg0)
{
    s32 ok;
    s64 n;
    u8 *d;
    u8 *p;
    void *c;
    u32 j;
    s32 al;

    n = func_L00_00527340(arg0, 0x1120, 0x1121, 2, 0x400, &ok);
    if (!ok) {
        return n;
    }
    d = p = arg0->f3C->f4;
    if (p[0] != (arg0->f0 >> 8) || p[1] != (arg0->f0 & 0xFF)) {
        ERR_put_error(0x14, 0x92, 0x10A, 0, 0);
        arg0->f0 = (arg0->f0 & 0xFF00) | p[1];
        al = 0x46;
        goto f_err;
    }
    p += 2;
    __builtin_memcpy(arg0->f54->f44, p, 0x20);
    p += 0x20;
    j = *p++;
    if (j > 0x20) {
        al = 0x2F;
        ERR_put_error(0x14, 0x92, 0x451, 0, 0);
        goto f_err;
    }
    if (j != 0 && j == arg0->fB0->f44 && libc_memcmp(p, arg0->fB0->f48, j) == 0) {
        arg0->f5C = 1;
    } else {
        arg0->f5C = 0;
        if (arg0->fB0->f44 != 0) {
            if (!ssl_get_new_session(arg0, 0)) {
                al = 0x50;
                goto f_err;
            }
        }
        arg0->fB0->f44 = j;
        libc_memcpy(arg0->fB0->f48, p, j);
    }
    p += j;
    c = arg0->f8->f38(p);
    if (c == NULL) {
        al = 0x2F;
        ERR_put_error(0x14, 0x92, 0xF8, 0, 0);
        goto f_err;
    }
    p += arg0->f8->f3C(NULL, NULL);
    if (sk_find((void *)ssl_get_sorted_ciphers(arg0), (s32)c) < 0) {
        al = 0x2F;
        ERR_put_error(0x14, 0x92, 0x105, 0, 0);
        goto f_err;
    }
    if (arg0->f5C && arg0->fB0->fAC != c && !(arg0->f100 & 8)) {
        al = 0x2F;
        ERR_put_error(0x14, 0x92, 0xC5, 0, 0);
        goto f_err;
    }
    arg0->f54->f15C = c;
    j = *p++;
    if (j != 0) {
        al = 0x2F;
        ERR_put_error(0x14, 0x92, 0x101, 0, 0);
        goto f_err;
    }
    if (p != d + n) {
        ERR_put_error(0x14, 0x92, 0x73, 0, 0);
        return -1;
    }
    return 1;
f_err:
    ssl3_send_alert(arg0, 2, al);
    return -1;
}
