/* cflags: @ee29 -O2 -G8 -fno-strict-aliasing */
#include "common.h"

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
extern void func_L00_00501F00(Type7 *, s32);
extern s32 func_L00_004F84C8(s32, s32, s32, s32, s32);
extern s32 func_L00_0051A700(void *);
extern s32 func_L00_0051A6F8(void *);
extern s32 func_L00_00520DC8(void *, void *, s32);
extern void *func_0011A370(void *, void *, s32);
extern s32 func_L00_004FD6B8(void *, s32, void *, void *, s32);
extern s32 func_L00_00501E20(Type7 *);

s32 func_L00_004FC9D8(Type7 *s) {
    void *rng = func_L00_00520E90();
    u8 *buf = s->init_buf->data;
    u8 *p;
    u8 *d;
    Type6 *sess;
    void *c;
    void *md;
    s32 i;
    s32 clear;
    s32 enc;
    s32 karg;

    p = buf;
    if (s->state == 0x1030) {
        if (!func_L00_005061D0(s->session->cipher, &c, &md)) {
            func_L00_00501F00(s, 1);
            func_L00_004F84C8(0x14, 0x66, 0xCE, 0, 0);
            return -1;
        }
        sess = s->session;
        *(p++) = 2;
        d = p + 9;
        i = s->method->put_cipher_by_char(sess->cipher, p);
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

        enc = sess->cipher->f18 & 0xFF;
        if (enc == 0) {
            enc = i;
        }
        if (i < enc) {
            func_L00_00501F00(s, 0);
            func_L00_004F84C8(0x14, 0x66, 0x8B, 0, 0);
            return -1;
        }
        clear = i - enc;
        p[1] = clear;
        p[0] = clear >> 8;
        p += 2;
        func_0011A370(d, sess->master_key, clear);
        d += clear;

        enc = func_L00_004FD6B8(sess->f90, enc, &sess->master_key[clear], d, s->s2->ssl2_rollback ? 2 : 1);
        if (enc <= 0) {
            func_L00_00501F00(s, 0);
            func_L00_004F84C8(0x14, 0x66, 0xD0, 0, 0);
            return -1;
        }
        if (s->options & 0x8000000) {
            d[1]++;
        }
        if (s->options & 0x10000000) {
            sess->master_key[clear]++;
        }
        p[1] = enc;
        p[0] = enc >> 8;
        p += 2;
        d += enc;
        karg = sess->key_arg_length;
        p[1] = karg;
        p[0] = karg >> 8;
        p += 2;
        func_0011A370(d, sess->key_arg, karg);
        d += karg;

        s->state = 0x1031;
        s->init_num = d - buf;
        s->init_off = 0;
    }
    return func_L00_00501E20(s);
}
