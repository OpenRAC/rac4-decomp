/* cflags: @ee29 -O2 -G8 -fno-strict-aliasing */
#include "common.h"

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
    s32 f44;
    u8 pad48[0x90 - 0x48];
    Type4 *f90;
    s32 f94;
    u8 pad98[0xAC - 0x98];
    s32 fAC;
    u8 padB0[0xB8 - 0xB0];
    s32 fB8;
} Type5;
typedef struct Type6 {
    u8 pad0[0x90];
    s32 f90;
    u8 conn_id[0xE8 - 0x94];
    s32 fE8;
    s32 fEC;
    s32 fF0;
    s32 fF4;
} Type6;
typedef struct D_004C04D0 {
    u8 pad0[0x80];
    s32 (*cb)(void *, s32, s32, s32);
    s32 arg;
} D_004C04D0;
typedef struct Type7 {
    s32 f0;
    u8 pad4[0x30 - 4];
    s32 state;
    u8 pad34[0x3C - 0x34];
    Type2 *init_buf;
    s32 f40;
    s32 f44;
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
    D_004C04D0 *fDC;
    u8 padE0[0x100 - 0xE0];
    unsigned long flags;
} Type7;
typedef struct Type8 {
    u8 pad0[0x3C];
    s32 (*put_cipher_by_char)(void *cipher, u8 *p);
} Type8;
typedef struct Type9 {
    s32 length;
    u8 *data;
} Type9;
typedef struct Type10 {
    u8 pad0[0xC];
    s32 ssl2_rollback;
} Type10;
typedef struct Type11 {
    u8 pad0[0x18];
    unsigned long f18;
} Type11;
typedef struct Type12 {
    u8 pad0[4];
    s32 key_arg_length;
    u8 key_arg[8];
    s32 master_key_length;
    u8 master_key[0x7C];
    void *f90;
    u8 pad94[0xAC - 0x94];
    Type11 *cipher;
} Type12;
typedef struct Type13 {
    u8 pad0[8];
    Type8 *method;
    u8 pad0C[0x30 - 0xC];
    s32 state;
    u8 pad34[0x3C - 0x34];
    Type9 *init_buf;
    s32 init_num;
    s32 init_off;
    u8 pad48[0x50 - 0x48];
    Type10 *s2;
    u8 pad54[0xB0 - 0x54];
    Type12 *session;
    u8 padB4[0x100 - 0xB4];
    long options;
} Type13;

/* OpenSSL SSLv2 client_hello (s2_clnt.c), with an info-callback on the error path */
typedef struct Type14 Type14;
typedef void (*Type15)(Type14 *, s32, s32, s32);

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
} Type18;

typedef struct {
    u8 pad0[0x80];
    Type15 info_callback;
    s32 info_arg;
} Type19;

struct Type14 {
    s32 version;
    u8 pad4[0x2C];
    s32 state;
    u8 pad34[0x8];
    Type18 *init_buf;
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

extern void *func_0011A370(void *, void *, s32);
extern void *memcpy(void *, const void *, unsigned int);
extern void *func_L00_004FFF68(Type14 *);
extern s32 func_L00_004FFFD0(Type14 *, void *, u8 *);
extern void *func_L00_00520E90(void);
extern s32 func_L00_00520DC8(void *, void *, s32);
extern s32 func_L00_00501E20(struct Type13 *);

s32 func_L00_004FC7B0(Type14 *s) {
    u8 *buf;
    u8 *p;
    u8 *d;
    s32 i;
    s32 n;
    Type15 cb = 0;
    s32 arg = 0;

    buf = s->init_buf->data;
    if (s->state == 0x1010) {
        if (s->session == 0 || s->session->ssl_version != s->version ||
            s->session->not_resumable) {
            if (!func_L00_00507530((Type7 *)s, 0)) {
                func_L00_00501F00((struct Type13 *)s, 0);
                return -1;
            }
        }

        p = buf;
        d = p + 9;
        *(p++) = 1;
        (p[0] = (u8)((2 >> 8) & 0xff), p[1] = (u8)(2 & 0xff)), p += 2;

        n = func_L00_004FFFD0(s, func_L00_004FFF68(s), d);
        d += n;

        if (n == 0) {
            if (s->info_callback != 0) {
                cb = s->info_callback;
                arg = s->info_arg;
            } else if (s->ctx->info_callback != 0) {
                cb = s->ctx->info_callback;
                arg = s->ctx->info_arg;
            }
            if (cb != 0) {
                cb(s, 0x4008, 1, arg);
            }
            func_L00_004F84C8(0x14, 0x65, 0xB5, 0, 0);
            return -1;
        }

        (p[0] = (u8)((n >> 8) & 0xff), p[1] = (u8)(n & 0xff)), p += 2;

        if (s->session->session_id_length > 0 && s->session->session_id_length <= 0x20) {
            i = s->session->session_id_length;
            (p[0] = (u8)((i >> 8) & 0xff), p[1] = (u8)(i & 0xff)), p += 2;
            func_0011A370(d, s->session->session_id, i);
            d += i;
        } else {
            (p[0] = (u8)((0 >> 8) & 0xff), p[1] = (u8)(0 & 0xff)), p += 2;
        }

        s->s2->challenge_length = 0x10;
        (p[0] = (u8)((0x10 >> 8) & 0xff), p[1] = (u8)(0x10 & 0xff)), p += 2;
        func_L00_00520DC8(func_L00_00520E90(), s->s2->challenge, 0x10);
        memcpy(d, s->s2->challenge, 0x10);
        d += 0x10;

        s->state = 0x1011;
        s->init_num = d - buf;
        s->init_off = 0;
    }
    return func_L00_00501E20((struct Type13 *)s);
}
